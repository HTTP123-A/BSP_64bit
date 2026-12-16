// xmenuaaebd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaaebd0e_types.h"

namespace game::xmenuaaebd0e {
constexpr u32 kTable_GuiMovie = 0xD5C270;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 UIContext_Construct(Word self, Word a1) { return callVia<s32>(k3_00AA9390, 0xAA9390, self, {a1}); }
inline s32 STL_Vector14hElements_Size(Word self) { return call<s32>(0xAAC910, self); }
inline s32 STL_Vector24hElements_Size(Word self) { return call<s32>(0xAAC970, self); }
inline String* STL_Allocate14hElements(Word self) { return call<String*>(0xAACD30, self); }
inline s32 STL_Allocate24hElements(Word self) { return call<s32>(0xAACD90, self); }
inline s32 function_AAE0C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE0C0, 0xAAE0C0, 0, {a1, a2, a3}); }
inline s32 function_AAE130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE130, 0xAAE130, 0, {a1, a2, a3}); }
inline s32 GuiStringRecord14_CopyConstruct(Word self, Word a1) { return call<s32>(0xAAE390, self, {a1}); }
inline s32 GuiStringRecord24_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AAE3F0, 0xAAE3F0, self, {a1}); }
inline s32 function_AAE520(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE520, 0xAAE520, 0, {a1, a2, a3}); }
inline s32 function_AAE580(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE580, 0xAAE580, 0, {a1, a2, a3}); }
inline s32 function_AAEB60() { return callVia<s32>(k3_00AAEB60, 0xAAEB60, 0); }
inline s32 function_AAEBD0() { return callVia<s32>(k3_00AAEBD0, 0xAAEBD0, 0); }
inline s32 function_AAEC40(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAEC40, 0xAAEC40, 0, {a1, a2, a3}); }
inline s32 function_AAECA0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAECA0, 0xAAECA0, 0, {a1, a2, a3}); }
inline String* function_AAEE60(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<String*>(k3_00AAEE60, 0xAAEE60, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAEF40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAAEF40, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAF080(Word a1, Word a2, Word a3) { return call<s32>(0xAAF080, 0, {a1, a2, a3}); }
inline s32 function_AAF0B0(Word a1, Word a2, Word a3) { return call<s32>(0xAAF0B0, 0, {a1, a2, a3}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAAF0E0, self, edx_, {a1, a2}); }
inline s32 STL_inst_AAF120(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAAF120, self, edx_, {a1, a2}); }
inline s32 function_AAF160(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AAF160, 0xAAF160, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AAF240(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAAF240, self, edx_, {a1, a2, a3, a4}); }
inline String* function_AAF4A0(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00AAF4A0, 0xAAF4A0, self, {a1, a2, a3}); }
inline s32 function_AAF4E0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAF4E0, 0xAAF4E0, self, {a1, a2, a3}); }
inline String* function_AAF6C0(Word self, Word a1, Word a2, Word a3) { return call<String*>(0xAAF6C0, self, {a1, a2, a3}); }
inline s32 function_AAF6F0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xAAF6F0, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
}
}
