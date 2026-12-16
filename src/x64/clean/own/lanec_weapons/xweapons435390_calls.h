// xweapons435390_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons435390_types.h"

namespace game::xweapons435390 {
constexpr u32 kTable_DialogCommandHidePanel = 0xCE4940;   // table of functions
constexpr u32 kTable_PlayerProfile = 0xCE3784;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kTable_logic_error_std = 0xD69248;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return call<s32>(0xBF6454, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 function_446080(Word self) { return call<s32>(0x446080, self); }
inline s32 STL_Pod32Range_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x446860, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod32Range_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x446A90, 0, {a1, a2, a3}); }
inline s32 STL_Pod32Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x446AE0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Pod32Range_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x446D10, 0, {a1, a2, a3}); }
inline s32 function_446E40(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x446E40, self, {a1, a2, a3}); }
inline s32 function_446FB0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x446FB0, self, {a1, a2, a3}); }
inline s32 function_447140() { return call<s32>(0x447140, 0); }
inline s32 PanelSequenceSlot_Assign(Word self, Word a1) { return callVia<s32>(k3_0044C7C0, 0x44C7C0, self, {a1}); }
}
}
