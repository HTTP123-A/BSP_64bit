// xscene5577a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5577a0e_types.h"

namespace game::xscene5577a0e {
constexpr u32 kTable_out_of_range_std = 0xD6926C;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = 0xCE44E0;   // "invalid map/set<T> iterator"
inline Ref<LoadingProgress>& g_E194B4 = global<Ref<LoadingProgress>>(0xE194B4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline Object_6* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_6*>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_47ED80(Word self) { return call<s32>(0x47ED80, self); }
inline s32 function_490D50() { return callVia<s32>(k3_00490D50, 0x490D50, 0); }
inline s32 function_552170(Word self, Word a1) { return call<s32>(0x552170, self, {a1}); }
inline Object_6* function_552430(Word self) { return call<Object_6*>(0x552430, self); }
inline Object_6* function_552450(Word self) { return call<Object_6*>(0x552450, self); }
inline Object_6* function_5524B0(Word self) { return call<Object_6*>(0x5524B0, self); }
inline Object_6* function_5524D0(Word self) { return call<Object_6*>(0x5524D0, self); }
inline Object_6* function_552510(Word self) { return call<Object_6*>(0x552510, self); }
inline Object_6* function_552530(Word self) { return call<Object_6*>(0x552530, self); }
inline Object_6* function_552630(Word self) { return call<Object_6*>(0x552630, self); }
inline Object_6* function_552650(Word self) { return call<Object_6*>(0x552650, self); }
inline s32 STL_SensitivityIterator_Next(Word self) { return call<s32>(0x552770, self); }
inline s32 function_552930(Word self, Word a1) { return call<s32>(0x552930, self, {a1}); }
inline s32 function_552980(Word self, Word a1) { return call<s32>(0x552980, self, {a1}); }
inline s32 function_552A00(Word self, Word a1) { return call<s32>(0x552A00, self, {a1}); }
inline s32 function_552A50(Word self, Word a1) { return call<s32>(0x552A50, self, {a1}); }
inline s32 function_552BA0(Word self, Word a1) { return call<s32>(0x552BA0, self, {a1}); }
inline s32 function_552BF0(Word self, Word a1) { return call<s32>(0x552BF0, self, {a1}); }
inline s32 STL_WordVectorMapIterator_Next(Word self) { return call<s32>(0x552D40, self); }
inline s32 function_552DB0(Word self) { return call<s32>(0x552DB0, self); }
inline s32 function_552E90(Word self) { return call<s32>(0x552E90, self); }
inline s32 function_553E30(Word self, Word a1) { return call<s32>(0x553E30, self, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x557590, self, {a1}); }
inline Object_2* function_557820(Word self, Word a1) { return callVia<Object_2*>(k3_00557820, 0x557820, self, {a1}); }
inline s32 function_5578C0(Word self, Word a1) { return callVia<s32>(k3_005578C0, 0x5578C0, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x55A3A0, self, edx_, {a1, a2}); }
inline s32 LoadingProgress_ComputeFraction(Word self, Word a1, Word a2) { return call<s32>(0x57BF10, self, {a1, a2}); }
}
}
