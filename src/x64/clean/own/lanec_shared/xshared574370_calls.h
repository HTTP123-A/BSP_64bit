// xshared574370_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared574370_types.h"

namespace game::xshared574370 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 STL_NativeStringRange_Assign(Word a1, Word a2, Word a3) { return call<s32>(0x48DA50, 0, {a1, a2, a3}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline Object_4* function_57FC60(Word self) { return call<Object_4*>(0x57FC60, self); }
inline Object_4* TMPL_Pod8_UninitCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<Object_4*>(0x582ED0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_58A080() { return callVia<s32>(k3_0058A080, 0x58A080, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58AD40, self, {a1, a2, a3, a4, a5}); }
inline s32 function_58D4B0(Word self, Word a1) { return call<s32>(0x58D4B0, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseSubtree(Word self, Word a1) { return call<s32>(0x5914B0, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseSubtree_591800(Word self, Word a1) { return call<s32>(0x591800, self, {a1}); }
inline s32 STL_MissionNestedCounterTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x591A30, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_MissionNestedCounterTree_EraseRange_591C00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x591C00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_591D90(Word self, Word a1) { return call<s32>(0x591D90, self, {a1}); }
inline s32 function_591E20(Word self, Word a1) { return call<s32>(0x591E20, self, {a1}); }
inline s32 STL_MissionDamageCounterTree_EraseSubtree(Word self, Word a1) { return call<s32>(0x592A20, self, {a1}); }
inline s32 STL_MissionKillCounterTree_EraseSubtree(Word self, Word a1) { return call<s32>(0x592EA0, self, {a1}); }
inline s32 function_5A0AC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x5A0AC0, self, {a1, a2, a3, a4, a5}); }
}
}
