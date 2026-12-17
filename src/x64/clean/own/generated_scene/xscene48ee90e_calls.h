// xscene48ee90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene48ee90e_types.h"

namespace game::xscene48ee90e {
constexpr u32 kTable_ListNode = game::exe::var::rdata::rdata_CE6600;   // table of functions
constexpr u32 kTable_SoldierType = game::exe::var::rdata::rdata_CE66DC;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_47EC60(Word self) { return callVia<s32>(k3_0047EC60, game::exe::fn::other::fn_47EC60, self); }
inline Object_22* STL_TrafficGroupList_AllocateSentinel() { return callVia<Object_22*>(k3_00485270, game::exe::fn::other::STL_TrafficGroupList_AllocateSentinel, 0); }
inline Object_23* function_485880(Word a1, Word a2, Word a3) { return callVia<Object_23*>(k3_00485880, game::exe::fn::scene::fn_485880, 0, {a1, a2, a3}); }
inline s32 PodPointerArray_Resize(Word self, Word a1) { return callVia<s32>(k3_00485990, game::exe::fn::other::BSP_PodPointerArray_Resize_00485990, self, {a1}); }
inline s32 TrafficStringPair_Destroy(Word self) { return callVia<s32>(k3_00489D50, game::exe::fn::other::BSP_TrafficStringPair_Destroy, self); }
inline s32 STL_inst(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0048E400, game::exe::fn::other::STL_inst_0048e400, self, {a1, a2, a3, a4, a5}); }
inline bool ScenePropertyBag_Contains(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_ScenePropertyBag_Contains, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 STL_Tree_ConstructNode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0048F390, game::exe::fn::other::STL_Tree_ConstructNode_0048F390, self, {a1, a2, a3, a4, a5}); }
inline s32 function_48FD20(Word self, Word a1) { return callVia<s32>(k3_0048FD20, game::exe::fn::other::fn_48FD20, self, {a1}); }
inline s32 function_491100() { return callVia<s32>(k3_00491100, game::exe::fn::scene::fn_491100, 0); }
inline s32 STL_Vector_InsertN_Pod18(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004932E0, game::exe::fn::other::STL_Vector_InsertN_Pod18_004932E0, self, {a1, a2, a3, a4}); }
inline s32 function_494770(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00494770, game::exe::fn::shared::fn_494770, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 function_494EF0(Word self, Word a1) { return callVia<s32>(k3_00494EF0, game::exe::fn::scene::fn_494EF0, self, {a1}); }
inline Object_6* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_6*>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
}
}
