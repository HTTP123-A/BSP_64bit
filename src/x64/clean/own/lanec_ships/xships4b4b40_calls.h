// xships4b4b40_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships4b4b40_types.h"

namespace game::xships4b4b40 {
constexpr u32 kTable_ShipyardStockRecord = game::exe::var::rdata::rdata_CF69A8;   // table of functions
inline s32* const table_E08214 = &global<s32>(game::exe::var::data::data_E08214);
namespace exe {
inline s32 function_A53170(Word self) { return call<s32>(game::exe::fn::other::fn_A53170, self); }
inline bool function_A53210(Word self) { return call<bool>(game::exe::fn::other::fn_A53210, self); }
inline s32 function_A53330(Word self, Word a1) { return call<s32>(game::exe::fn::other::fn_A53330, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_StringRange_Destroy_1C(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE520, game::exe::fn::other::STL_StringRange_Destroy_1C, self, edx_, {a1, a2}); }
inline Object_11* function_582E10() { return callVia<Object_11*>(k3_00582E10, game::exe::fn::other::fn_582E10, 0); }
inline s32 STL_MissionObjectivePair_DestroyStrings(Word self) { return callVia<s32>(k3_00585FF0, game::exe::fn::script::STL_MissionObjectivePair_DestroyStrings, self); }
inline s32 STL_MissionObjectiveTree_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_0058BCD0, game::exe::fn::script::STL_MissionObjectiveTree_EraseSubtree, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00591C00, game::exe::fn::script::STL_MissionNestedCounterTree_EraseRange_00591c00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_591E20(Word self, Word a1) { return callVia<s32>(k3_00591E20, game::exe::fn::other::fn_591E20, self, {a1}); }
inline s32 STL_PushHeap_Int(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0061D5C0, game::exe::fn::other::STL_PushHeap_Int_0061D5C0, self, edx_, {a1, a2}); }
inline s32 function_61E650(Word self, Word a1) { return callVia<s32>(k3_0061E650, game::exe::fn::other::fn_61E650, self, {a1}); }
inline s32 STL_Median_Int(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0061E900, game::exe::fn::other::STL_Median_Int_0061E900, self, edx_, {a1}); }
inline s32 STL_MakeHeap_Int(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0061EA30, game::exe::fn::other::STL_MakeHeap_Int_0061EA30, self, edx_, {a1, a2}); }
inline s32 STL_InsertionSort_Int(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0061EAB0, game::exe::fn::other::STL_InsertionSort_Int_0061EAB0, self, edx_, {a1}); }
inline s32 STL_UnguardedPartition_Int(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0061EF80, game::exe::fn::other::STL_UnguardedPartition_Int_0061EF80, self, edx_, {a1}); }
inline s32 STL_SortHeap_Int(Word self, Word edx_) { return callRegistersVia<s32>(k3_0061F7E0, game::exe::fn::other::STL_SortHeap_Int_0061F7E0, self, edx_); }
inline s32 NativeStringPairInt_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00622F90, game::exe::fn::other::BSP_NativeStringPairInt_Construct_00622F90, self, {a1, a2}); }
inline s32 STL_IntroSortLoop(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00623170, game::exe::fn::other::STL_IntroSortLoop_00623170, self, edx_, {a1}); }
inline Object_31* function_625AB0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_31*>(k3_00625AB0, game::exe::fn::other::fn_625AB0, self, {a1, a2, a3, a4}); }
inline Object_12* function_62BFB0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_12*>(k3_0062BFB0, game::exe::fn::other::fn_62BFB0, self, {a1, a2, a3, a4}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00669CF0, game::exe::fn::other::STL_Vector_Assign_00669CF0, self, {a1}); }
inline s32 STL_Vector_Size(Word self) { return callVia<s32>(k3_00750A70, game::exe::fn::other::STL_Vector_Size_00750a70, self); }
inline s32 STL_allocator_allocate(Word self) { return callVia<s32>(k3_00750F90, game::exe::fn::other::STL_allocator_allocate_00750f90, self); }
inline s32 STL_inst_7521C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007521C0, game::exe::fn::other::STL_inst_007521c0, 0, {a1, a2, a3}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(game::exe::fn::other::STL_inst_00752900, self, edx_, {a1, a2}); }
inline s32 STL_inst_752AB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00752AB0, game::exe::fn::other::STL_inst_00752ab0, self, {a1, a2, a3}); }
inline s32 STL_inst_752C80(Word self, Word a1, Word a2) { return callVia<s32>(k3_00752C80, game::exe::fn::other::STL_inst_00752c80, self, {a1, a2}); }
inline s32 STL_inst_7534D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_007534D0, game::exe::fn::other::STL_inst_007534d0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_inst_754220(Word self) { return callVia<s32>(k3_00754220, game::exe::fn::other::STL_inst_00754220, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00754260, game::exe::fn::other::STL_xlen_throw_00754260, 0); }
inline bool STL_inst_754330(Word self, Word a1) { return callVia<bool>(k3_00754330, game::exe::fn::other::STL_inst_00754330, self, {a1}); }
inline s32 function_843020(Word self) { return callVia<s32>(k3_00843020, game::exe::fn::ships::fn_843020, self); }
inline s32 STL_DestroyRangeShipyardStock(Word a1, Word a2) { return callVia<s32>(k3_00845A00, game::exe::fn::ships::STL_DestroyRangeShipyardStock_00845A00, 0, {a1, a2}); }
inline s32 function_8470C0() { return callVia<s32>(k3_008470C0, game::exe::fn::ships::fn_8470C0, 0); }
inline s32 function_8484A0(Word self, Word a1) { return callVia<s32>(k3_008484A0, game::exe::fn::ships::fn_8484A0, self, {a1}); }
inline s32 STL_UninitializedCopyShipyardStock(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::ships::STL_UninitializedCopyShipyardStock_008490C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_FillShipyardStock(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008493F0, game::exe::fn::ships::STL_FillShipyardStock_008493F0, 0, {a1, a2, a3}); }
inline u32 function_849570(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00849570, game::exe::fn::ships::fn_849570, self, {a1, a2, a3}); }
inline s32 function_8495B0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008495B0, game::exe::fn::ships::fn_8495B0, 0, {a1, a2, a3}); }
inline s32 function_849630(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00849630, game::exe::fn::other::fn_849630, self, {a1, a2, a3}); }
}
}
