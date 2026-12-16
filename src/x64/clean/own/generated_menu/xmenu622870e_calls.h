// xmenu622870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu622870e_types.h"

namespace game::xmenu622870e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return call<s32>(0x61F2C0, self); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, 0x61F540, self, {a1}); }
inline s32 STL_Copy_RewardsRecord10(Word a1, Word a2, Word a3) { return call<s32>(0x61F6D0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_RewardsRecord10(Word a1, Word a2, Word a3) { return call<s32>(0x61F8A0, 0, {a1, a2, a3}); }
inline s32 RewardsScreen_RefreshPage(Word self, Word a1) { return call<s32>(0x621C60, self, {a1}); }
inline RewardsScoreRow* STL_Copy_RewardsScoreRow(Word a1, Word a2, Word a3) { return call<RewardsScoreRow*>(0x622990, 0, {a1, a2, a3}); }
inline s32 function_624330(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x624330, self, edx_, {a1, a2, a3, a4}); }
inline bool STL_UninitFillN_RewardsRecord10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<bool>(0x624400, self, edx_, {a1, a2, a3, a4}); }
}
}
