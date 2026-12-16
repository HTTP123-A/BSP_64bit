// xmenu624550_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu624550_types.h"

namespace game::xmenu624550 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
inline Ref<Object_21>& g_E19698 = global<Ref<Object_21>>(0xE19698);
namespace exe {
inline s32 STL_PopHeap_RewardsScoreRow_placed(Word self, Word edx_, Word a1, const void* arguments) { return callPlaced<s32>(0x622D70, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {a1}, arguments); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 function_61C8E0(Word self) { return call<s32>(0x61C8E0, self); }
inline s32 function_61D270(Word self) { return call<s32>(0x61D270, self); }
inline s32 function_61D2D0(Word self) { return call<s32>(0x61D2D0, self); }
inline s32 function_61D330(Word self) { return call<s32>(0x61D330, self); }
inline s32 function_61E220(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x61E220, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_61E840(Word a1, Word a2, Word a3) { return call<s32>(0x61E840, 0, {a1, a2, a3}); }
inline s32 function_61EF40(Word a1, Word a2, Word a3) { return call<s32>(0x61EF40, 0, {a1, a2, a3}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return call<s32>(0x61F2C0, self); }
inline s32 function_61F3B0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x61F3B0, self, {a1, a2, a3}); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, 0x61F540, self, {a1}); }
inline s32 ProfileBonusRecord_DestroyStrings(Word self) { return callVia<s32>(k3_0061F630, 0x61F630, self); }
inline s32 STL_Copy_RewardsRecord10(Word a1, Word a2, Word a3) { return call<s32>(0x61F6D0, 0, {a1, a2, a3}); }
inline s32 RewardsScoreRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622790, 0x622790, self, {a1}); }
inline s32 RewardsRecord10_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00622870, 0x622870, self, {a1}); }
inline s32 function_6228D0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6228D0, self, {a1, a2, a3}); }
inline s32 STL_Fill_RewardsRecord10(Word a1, Word a2, Word a3) { return call<s32>(0x622A10, 0, {a1, a2, a3}); }
inline s32 STL_PopHeapStep_RewardsScoreRow(Word self, Word edx_) { return callRegisters<s32>(0x622BF0, self, edx_); }
inline s32 function_623130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00623130, 0x623130, 0, {a1, a2, a3}); }
inline s32 STL_MakeHeap_RewardsScoreRow(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6233B0, self, edx_, {a1, a2}); }
inline s32 STL_InsertionSort_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x623410, self, edx_, {a1}); }
inline s32 function_623540(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x623540, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitCopy_RewardsRecord10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6235D0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_623F30() { return callVia<s32>(k3_00623F30, 0x623F30, 0); }
inline s32 function_623FA0() { return callVia<s32>(k3_00623FA0, 0x623FA0, 0); }
inline s32 function_624010() { return callVia<s32>(k3_00624010, 0x624010, 0); }
inline s32 function_6242A0(Word a1, Word a2, Word a3) { return call<s32>(0x6242A0, 0, {a1, a2, a3}); }
inline s32 function_6242D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006242D0, 0x6242D0, 0, {a1, a2, a3}); }
inline s32 function_6243C0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x6243C0, self, edx_, {a1, a2}); }
inline s32 STL_Median_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x624550, self, edx_, {a1}); }
inline s32 STL_UnguardedPartition_RewardsScoreRow(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x624E40, self, edx_, {a1}); }
inline s32 STL_SortHeap_RewardsScoreRow(Word self, Word edx_) { return callRegisters<s32>(0x6251E0, self, edx_); }
inline s32 function_625340(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00625340, 0x625340, self, {a1, a2, a3}); }
inline Object_16* function_6253E0(Word self, Word a1, Word a2, Word a3) { return callVia<Object_16*>(k3_006253E0, 0x6253E0, self, {a1, a2, a3}); }
inline s32 function_6255E0(Word a1, Word a2) { return callVia<s32>(k3_006255E0, 0x6255E0, 0, {a1, a2}); }
inline s32 function_625CB0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x625CB0, self, {a1, a2, a3}); }
inline s32 function_625CE0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x625CE0, self, {a1, a2, a3}); }
inline s32 STL_RewardsScoreRows_Sort(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x625D10, self, edx_, {a1}); }
}
}
