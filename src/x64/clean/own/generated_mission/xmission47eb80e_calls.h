// xmission47eb80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission47eb80e_types.h"

namespace game::xmission47eb80e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Record4C_Copy(Word self, Word a1) { return callVia<s32>(k3_0047D2E0, game::exe::fn::other::BSP_Record4C_Copy, self, {a1}); }
inline s32 Record4C_CopyAssign(Word self, Word a1) { return callVia<s32>(k3_0047F9C0, game::exe::fn::other::BSP_Record4C_CopyAssign_0047F9C0, self, {a1}); }
inline s32 STL_Record4CRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004839B0, game::exe::fn::other::STL_Record4CRange_Copy_004839B0, 0, {a1, a2, a3}); }
inline s32 function_486C60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00486C60, game::exe::fn::mission::fn_486C60, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_BitIterator_Advance(Word self, Word a1) { return callVia<s32>(k3_0048D3B0, game::exe::fn::other::STL_BitIterator_Advance_0048D3B0, self, {a1}); }
inline Object_5* function_48E190(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_0048E190, game::exe::fn::mission::fn_48E190, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_CheckedDwordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_00492210, game::exe::fn::other::STL_CheckedDwordVector_Resize_00492210, self, {a1, a2}); }
inline s32 STL_Vector_InsertN_Record4C(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00493A00, game::exe::fn::other::STL_Vector_InsertN_Record4C_00493A00, self, {a1, a2, a3, a4}); }
inline s32 function_49E150(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049E150, game::exe::fn::shared::fn_49E150, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_ClassKeyTree_IncrementIterator(Word self) { return callVia<s32>(k3_004A73A0, game::exe::fn::other::STL_ClassKeyTree_IncrementIterator_004a73a0, self); }
inline s32 STL_ClassKeyTree_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_004A8AC0, game::exe::fn::other::STL_ClassKeyTree_DestroySubtree_004a8ac0, self, {a1}); }
inline s32 STL_CheckedFloatVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8F10, game::exe::fn::other::STL_CheckedFloatVector_Resize_004a8f10, self, {a1, a2}); }
inline s32 STL_CheckedClassWordVector_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_004A8FD0, game::exe::fn::other::STL_CheckedClassWordVector_Resize_004a8fd0, self, {a1, a2}); }
inline Object_12* GameClassRegistry_GetSingleton(Word self) { return callVia<Object_12*>(k3_004A9890, game::exe::fn::app::BSP_GameClassRegistry_GetSingleton, self); }
}
}
