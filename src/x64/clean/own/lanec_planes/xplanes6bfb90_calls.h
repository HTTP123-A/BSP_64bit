// xplanes6bfb90_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6bfb90_types.h"

namespace game::xplanes6bfb90 {
constexpr u32 kTable_CG = 0xCF88F8;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 function_6BA790(Word self) { return call<s32>(0x6BA790, self); }
inline s32 function_6BA830(Word self) { return call<s32>(0x6BA830, self); }
inline s32 function_6BA890(Word self) { return call<s32>(0x6BA890, self); }
inline s32 function_6BB7F0(Word self) { return call<s32>(0x6BB7F0, self); }
inline s32 function_6BB850(Word self) { return call<s32>(0x6BB850, self); }
inline s32 function_6BB8B0(Word self) { return call<s32>(0x6BB8B0, self); }
inline s32 STL_Fill20(Word a1, Word a2, Word a3) { return call<s32>(0x6BBBD0, 0, {a1, a2, a3}); }
inline s32 STL_Fill20_6BBCA0(Word a1, Word a2, Word a3) { return call<s32>(0x6BBCA0, 0, {a1, a2, a3}); }
inline s32 STL_Copy20(Word a1, Word a2, Word a3) { return call<s32>(0x6BBE70, 0, {a1, a2, a3}); }
inline bool AirOps_SquadronTargetWithinRange(Word self) { return callVia<bool>(k3_006BC5E0, 0x6BC5E0, self); }
inline s32 function_6BE920(Word a1, Word a2, Word a3) { return call<s32>(0x6BE920, 0, {a1, a2, a3}); }
inline s32 function_6BEC70(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6BEC70, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6BECB0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006BECB0, 0x6BECB0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6BECF0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6BECF0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6C0210(Word a1, Word a2, Word a3) { return callVia<s32>(k3_006C0210, 0x6C0210, 0, {a1, a2, a3}); }
inline s32 function_6C0240(Word a1, Word a2, Word a3) { return call<s32>(0x6C0240, 0, {a1, a2, a3}); }
inline s32 STL_UninitFillN20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6C02F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_6C03B0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_006C03B0, 0x6C03B0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_UninitFillN20_6C03F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x6C03F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_List_Clear(Word self) { return call<s32>(0x6C1430, self); }
inline s32 STL_CopyBackward_Thunk(Word a1, Word a2, Word a3) { return call<s32>(0x6C1750, 0, {a1, a2, a3}); }
inline s32 function_6C1790(Word a1, Word a2, Word a3) { return call<s32>(0x6C1790, 0, {a1, a2, a3}); }
inline s32 function_6C17D0(Word a1, Word a2, Word a3) { return call<s32>(0x6C17D0, 0, {a1, a2, a3}); }
inline s32 function_6C4C40(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C4C40, self, {a1, a2, a3}); }
inline s32 function_6C4D00(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C4D00, self, {a1, a2, a3}); }
inline s32 function_6C4D40(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C4D40, self, {a1, a2, a3}); }
inline s32 function_6C6D80(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C6D80, self, {a1, a2, a3}); }
inline s32 function_6C6DB0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C6DB0, self, {a1, a2, a3}); }
inline s32 function_6C6DE0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x6C6DE0, self, {a1, a2, a3}); }
inline s32 STL_ListIter_RemoveCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegisters<s32>(0x6C6F90, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 function_6C8A70() { return callVia<s32>(k3_006C8A70, 0x6C8A70, 0); }
inline s32 function_6C8AE0() { return callVia<s32>(k3_006C8AE0, 0x6C8AE0, 0); }
inline s32 function_6C8B50() { return callVia<s32>(k3_006C8B50, 0x6C8B50, 0); }
}
}
