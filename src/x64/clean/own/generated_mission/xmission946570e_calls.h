// xmission946570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission946570e_types.h"

namespace game::xmission946570e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_644620(Word self) { return call<s32>(0x644620, self); }
inline s32 function_647370() { return callVia<s32>(k3_00647370, 0x647370, 0); }
inline Object_18* SpawnList_LinkNode(Word a1, Word a2, Word a3) { return call<Object_18*>(0x943C00, 0, {a1, a2, a3}); }
inline s32 spawn_member_copy_backward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009444C0, 0x9444C0, 0, {a1, a2, a3}); }
inline s32 record_swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_00945E00, 0x945E00, self, edx_); }
inline s32 spawn_member_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegisters<s32>(0x945EE0, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 record_rotate(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_009460B0, 0x9460B0, self, edx_, {a1, a2, a3}); }
inline s32 spawn_member_pop_heap(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_009462B0, 0x9462B0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 spawn_member_median3(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00946610, 0x946610, self, edx_, {a1, a2}); }
inline s32 function_946AF0(Word self, Word a1) { return call<s32>(0x946AF0, self, {a1}); }
}
}
