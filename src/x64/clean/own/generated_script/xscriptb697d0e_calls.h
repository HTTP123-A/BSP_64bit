// xscriptb697d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscriptb697d0e_types.h"

namespace game::xscriptb697d0e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 function_B68130(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B68130, 0xB68130, self, edx_); }
inline s32 function_B695E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B695E0, 0xB695E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_B696C0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B696C0, 0xB696C0, self, edx_, {a1}); }
inline s32 function_B69740(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00B69740, 0xB69740, self, edx_, {a1, a2}); }
inline s32 function_B697D0(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B697D0, 0xB697D0, self, edx_, {a1}); }
inline s32 function_B69A10(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B69A10, 0xB69A10, self, edx_, {a1}); }
inline s32 function_B69CC0(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B69CC0, 0xB69CC0, self, edx_); }
inline s32 function_B69F50(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00B69F50, 0xB69F50, self, edx_, {a1}); }
inline s32 STL_Vector_Size(Word self) { return call<s32>(0xB6BDD0, self); }
inline s32 function_B6BF50(Word self) { return call<s32>(0xB6BF50, self); }
inline s32 function_B6C4E0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB6C4E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_B6C5D0(Word a1, Word a2, Word a3) { return call<s32>(0xB6C5D0, 0, {a1, a2, a3}); }
inline s32 function_B6C780(Word a1, Word a2, Word a3) { return call<s32>(0xB6C780, 0, {a1, a2, a3}); }
inline s32 function_B6C850(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB6C850, self, {a1, a2, a3}); }
inline s32 function_B6CA30(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB6CA30, self, {a1, a2, a3}); }
inline s32 function_B6CAD0() { return callVia<s32>(k3_00B6CAD0, 0xB6CAD0, 0); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 STL_NativeStringRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x44BC50, 0, {a1, a2, a3}); }
}
}
