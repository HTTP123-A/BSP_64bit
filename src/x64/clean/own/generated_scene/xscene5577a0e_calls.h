// xscene5577a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5577a0e_types.h"

namespace game::xscene5577a0e {
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
inline Ref<LoadingProgress>& g_E194B4 = global<Ref<LoadingProgress>>(game::exe::var::data::loadingScreen);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_6* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_6*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_47ED80(Word self) { return callVia<s32>(k3_0047ED80, game::exe::fn::other::fn_47ED80, self); }
inline s32 function_490D50() { return callVia<s32>(k3_00490D50, game::exe::fn::scene::fn_490D50, 0); }
inline s32 function_552170(Word self, Word a1) { return callVia<s32>(k3_00552170, game::exe::fn::other::fn_552170, self, {a1}); }
inline Object_6* function_552430(Word self) { return callVia<Object_6*>(k3_00552430, game::exe::fn::other::fn_552430, self); }
inline Object_6* function_552450(Word self) { return callVia<Object_6*>(k3_00552450, game::exe::fn::other::fn_552450, self); }
inline Object_6* function_5524B0(Word self) { return callVia<Object_6*>(k3_005524B0, game::exe::fn::other::fn_5524B0, self); }
inline Object_6* function_5524D0(Word self) { return callVia<Object_6*>(k3_005524D0, game::exe::fn::other::fn_5524D0, self); }
inline Object_6* function_552510(Word self) { return callVia<Object_6*>(k3_00552510, game::exe::fn::other::fn_552510, self); }
inline Object_6* function_552530(Word self) { return callVia<Object_6*>(k3_00552530, game::exe::fn::other::fn_552530, self); }
inline Object_6* function_552630(Word self) { return callVia<Object_6*>(k3_00552630, game::exe::fn::other::fn_552630, self); }
inline Object_6* function_552650(Word self) { return callVia<Object_6*>(k3_00552650, game::exe::fn::other::fn_552650, self); }
inline s32 STL_SensitivityIterator_Next(Word self) { return callVia<s32>(k3_00552770, game::exe::fn::other::STL_SensitivityIterator_Next_00552770, self); }
inline s32 function_552930(Word self, Word a1) { return callVia<s32>(k3_00552930, game::exe::fn::other::fn_552930, self, {a1}); }
inline s32 function_552980(Word self, Word a1) { return callVia<s32>(k3_00552980, game::exe::fn::other::fn_552980, self, {a1}); }
inline s32 function_552A00(Word self, Word a1) { return callVia<s32>(k3_00552A00, game::exe::fn::other::fn_552A00, self, {a1}); }
inline s32 function_552A50(Word self, Word a1) { return callVia<s32>(k3_00552A50, game::exe::fn::other::fn_552A50, self, {a1}); }
inline s32 function_552BA0(Word self, Word a1) { return callVia<s32>(k3_00552BA0, game::exe::fn::other::fn_552BA0, self, {a1}); }
inline s32 function_552BF0(Word self, Word a1) { return callVia<s32>(k3_00552BF0, game::exe::fn::other::fn_552BF0, self, {a1}); }
inline s32 STL_WordVectorMapIterator_Next(Word self) { return callVia<s32>(k3_00552D40, game::exe::fn::other::STL_WordVectorMapIterator_Next_00552D40, self); }
inline s32 function_552DB0(Word self) { return callVia<s32>(k3_00552DB0, game::exe::fn::other::fn_552DB0, self); }
inline s32 function_552E90(Word self) { return callVia<s32>(k3_00552E90, game::exe::fn::other::fn_552E90, self); }
inline s32 function_553E30(Word self, Word a1) { return callVia<s32>(k3_00553E30, game::exe::fn::other::fn_553E30, self, {a1}); }
inline s32 STL_CheckedWordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00557590, game::exe::fn::other::STL_CheckedWordVector_CopyConstruct_00557590, self, {a1}); }
inline Object_2* function_557820(Word self, Word a1) { return callVia<Object_2*>(k3_00557820, game::exe::fn::scene::fn_557820, self, {a1}); }
inline s32 function_5578C0(Word self, Word a1) { return callVia<s32>(k3_005578C0, game::exe::fn::script::fn_5578C0, self, {a1}); }
inline s32 STL_StringVectorRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0055A3A0, game::exe::fn::other::STL_StringVectorRange_Destroy_0055A3A0, self, edx_, {a1, a2}); }
inline s32 LoadingProgress_ComputeFraction(Word self, Word a1, Word a2) { return callVia<s32>(k3_0057BF10, game::exe::fn::other::BSP_LoadingProgress_ComputeFraction, self, {a1, a2}); }
}
}
