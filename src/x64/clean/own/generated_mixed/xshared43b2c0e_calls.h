// xshared43b2c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared43b2c0e_types.h"

namespace game::xshared43b2c0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_ScopedByteOverride = 0xCE42C0;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<Object_2>& g_F8D394 = global<Ref<Object_2>>(0xF8D394);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_420B60(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00420B60, 0x420B60, self, {a1, a2, a3, a4}); }
inline s32 STL_Pod8Range_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x43B920, 0, {a1, a2, a3}); }
inline Object_4* function_43BF10(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_4*>(k3_0043BF10, 0x43BF10, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Record10hRange_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x43D330, self, edx_, {a1, a2, a3, a4}); }
}
}
