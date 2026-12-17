// xmission946570e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission946570e_types.h"

namespace game::xmission946570e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_644620(Word self) { return callVia<s32>(k3_00644620, game::exe::fn::other::fn_644620, self); }
inline s32 function_647370() { return callVia<s32>(k3_00647370, game::exe::fn::script::fn_647370, 0); }
inline Object_18* SpawnList_LinkNode(Word a1, Word a2, Word a3) { return callVia<Object_18*>(k3_00943C00, game::exe::fn::other::BSP_SpawnList_LinkNode, 0, {a1, a2, a3}); }
inline s32 spawn_member_copy_backward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009444C0, game::exe::fn::other::spawn_member_copy_backward_009444c0, 0, {a1, a2, a3}); }
inline s32 record_swap(Word self, Word edx_) { return callRegistersVia<s32>(k3_00945E00, game::exe::fn::other::record_swap_00945e00, self, edx_); }
inline s32 spawn_member_adjust_heap(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_00945EE0, game::exe::fn::other::spawn_member_adjust_heap_00945ee0, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 record_rotate(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_009460B0, game::exe::fn::other::record_rotate_009460b0, self, edx_, {a1, a2, a3}); }
inline s32 spawn_member_pop_heap(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_009462B0, game::exe::fn::other::spawn_member_pop_heap_009462b0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 spawn_member_median3(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00946610, game::exe::fn::other::spawn_member_median3_00946610, self, edx_, {a1, a2}); }
inline s32 function_946AF0(Word self, Word a1) { return callVia<s32>(k3_00946AF0, game::exe::fn::other::fn_946AF0, self, {a1}); }
}
}
