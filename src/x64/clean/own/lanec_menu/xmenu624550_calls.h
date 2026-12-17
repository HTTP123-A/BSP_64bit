// xmenu624550_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu624550_types.h"

namespace game::xmenu624550 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline Ref<Object_21>& g_E19698 = global<Ref<Object_21>>(game::exe::var::menu::pleaseWait);
namespace exe {
inline s32 STL_PopHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(game::exe::fn::other::STL_PopHeap_RewardsScoreRow_00622D70, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return callVia<s32>(k3_004D6790, game::exe::fn::gui::addPage, self, {a1}); }
inline s32 function_61C8E0(Word self) { return callVia<s32>(k3_0061C8E0, game::exe::fn::other::fn_61C8E0, self); }
inline s32 function_61D270(Word self) { return callVia<s32>(k3_0061D270, game::exe::fn::other::fn_61D270, self); }
inline s32 function_61D2D0(Word self) { return callVia<s32>(k3_0061D2D0, game::exe::fn::menu::fn_61D2D0, self); }
inline s32 function_61D330(Word self) { return callVia<s32>(k3_0061D330, game::exe::fn::menu::fn_61D330, self); }
inline s32 function_61E220(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0061E220, game::exe::fn::mission::fn_61E220, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_61E840(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061E840, game::exe::fn::other::fn_61E840, 0, {a1, a2, a3}); }
inline s32 function_61EF40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061EF40, game::exe::fn::mission::fn_61EF40, 0, {a1, a2, a3}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return callVia<s32>(k3_0061F2C0, game::exe::fn::other::BSP_RewardsScoreRow_DestroyStrings, self); }
inline s32 function_61F3B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061F3B0, game::exe::fn::other::fn_61F3B0, self, {a1, a2, a3}); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, game::exe::fn::other::BSP_RewardsScoreRow_Assign, self, {a1}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, game::exe::fn::other::BSP_ProfileBonusRecord_DestroyStrings, self); }
inline s32 STL_Copy_RewardsRecord10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061F6D0, game::exe::fn::other::STL_Copy_RewardsRecord10_0061F6D0, 0, {a1, a2, a3}); }
inline s32 RewardsScoreRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622790, game::exe::fn::other::BSP_RewardsScoreRow_CopyConstruct, self, {a1}); }
inline s32 RewardsRecord10_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622870, game::exe::fn::other::BSP_RewardsRecord10_CopyConstruct, self, {a1}); }
inline s32 function_6228D0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_006228D0, game::exe::fn::other::fn_6228D0, self, {a1, a2, a3}); }
inline s32 STL_Fill_RewardsRecord10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00622A10, game::exe::fn::other::STL_Fill_RewardsRecord10_00622A10, 0, {a1, a2, a3}); }
inline s32 STL_PopHeapStep_RewardsScoreRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_00622BF0, game::exe::fn::other::STL_PopHeapStep_RewardsScoreRow_00622BF0, self, edx_); }
inline s32 function_623130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00623130, game::exe::fn::menu::fn_623130, 0, {a1, a2, a3}); }
inline s32 STL_MakeHeap_RewardsScoreRow(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006233B0, game::exe::fn::other::STL_MakeHeap_RewardsScoreRow_006233B0, self, edx_, {a1, a2}); }
inline s32 STL_InsertionSort_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00623410, game::exe::fn::other::STL_InsertionSort_RewardsScoreRow_00623410, self, edx_, {a1}); }
inline s32 function_623540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00623540, game::exe::fn::other::fn_623540, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_RewardsRecord10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(game::exe::fn::app::STL_UninitCopy_RewardsRecord10_006235D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_623F30() { return callVia<s32>(k3_00623F30, game::exe::fn::mission::fn_623F30, 0); }
inline s32 function_623FA0() { return callVia<s32>(k3_00623FA0, game::exe::fn::menu::fn_623FA0, 0); }
inline s32 function_624010() { return callVia<s32>(k3_00624010, game::exe::fn::menu::fn_624010, 0); }
inline s32 function_6242A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006242A0, game::exe::fn::other::fn_6242A0, 0, {a1, a2, a3}); }
inline s32 function_6242D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006242D0, game::exe::fn::menu::fn_6242D0, 0, {a1, a2, a3}); }
inline s32 function_6243C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_006243C0, game::exe::fn::menu::fn_6243C0, self, edx_, {a1, a2}); }
inline s32 STL_Median_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00624550, game::exe::fn::other::STL_Median_RewardsScoreRow_00624550, self, edx_, {a1}); }
inline s32 STL_UnguardedPartition_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegisters<s32>(game::exe::fn::other::STL_UnguardedPartition_RewardsScoreRow_00624E40, self, edx_, {a1}); }
inline s32 STL_SortHeap_RewardsScoreRow(Word self, Word edx_) { return callRegistersVia<s32>(k3_006251E0, game::exe::fn::other::STL_SortHeap_RewardsScoreRow_006251E0, self, edx_); }
inline s32 function_625340(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00625340, game::exe::fn::menu::fn_625340, self, {a1, a2, a3}); }
inline Object_16* function_6253E0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_006253E0, game::exe::fn::menu::fn_6253E0, self, {a1, a2, a3}); }
inline s32 function_6255E0(Word a1, Word a2) { return callVia<s32>(k3_006255E0, game::exe::fn::menu::fn_6255E0, 0, {a1, a2}); }
inline s32 function_625CB0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00625CB0, game::exe::fn::other::fn_625CB0, self, {a1, a2, a3}); }
inline s32 function_625CE0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00625CE0, game::exe::fn::other::fn_625CE0, self, {a1, a2, a3}); }
inline s32 STL_RewardsScoreRows_Sort(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00625D10, game::exe::fn::other::STL_RewardsScoreRows_Sort, self, edx_, {a1}); }
}
}
