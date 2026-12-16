#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hacb550_types.h"

namespace game::hacb550 {

namespace exe {
inline s32 STL_PointerVector_CopyConstruct(Word self, Word a1) { return call<s32>(0xAA4C50, self, {a1}); }
inline s32 function_AC9050(Word self) { return call<s32>(0xAC9050, self); }
inline Object_2* function_AC92C0(Word self) { return call<Object_2*>(0xAC92C0, self); }
inline s32 function_ACA6C0() { return callVia<s32>(k3_00ACA6C0, 0xACA6C0, 0); }
inline s32 STL_DwordVectorRecordRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xACA730, self, edx_, {a1, a2}); }
inline s32 function_ACA7E0(Word self, Word a1) { return callVia<s32>(k3_00ACA7E0, 0xACA7E0, self, {a1}); }
inline Object_2* function_ACACA0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Object_2*>(k3_00ACACA0, 0xACACA0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_ACB200(Word a1, Word a2, Word a3) { return call<s32>(0xACB200, 0, {a1, a2, a3}); }
inline Object_2* function_ACB380(Word self, Word a1, Word a2, Word a3) { return callVia<Object_2*>(k3_00ACB380, 0xACB380, self, {a1, a2, a3}); }
inline Object_2* function_ACB520(Word self, Word a1, Word a2, Word a3) { return call<Object_2*>(0xACB520, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
