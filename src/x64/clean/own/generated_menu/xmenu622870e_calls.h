// xmenu622870e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu622870e_types.h"

namespace game::xmenu622870e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 RewardsScoreRow_DestroyStrings(Word self) { return callVia<s32>(k3_0061F2C0, game::exe::fn::other::BSP_RewardsScoreRow_DestroyStrings, self); }
inline s32 RewardsScoreRow_Assign(Word self, Word a1) { return callVia<s32>(k3_0061F540, game::exe::fn::other::BSP_RewardsScoreRow_Assign, self, {a1}); }
inline s32 STL_Copy_RewardsRecord10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061F6D0, game::exe::fn::other::STL_Copy_RewardsRecord10_0061F6D0, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward_RewardsRecord10(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0061F8A0, game::exe::fn::other::STL_CopyBackward_RewardsRecord10_0061F8A0, 0, {a1, a2, a3}); }
inline s32 RewardsScreen_RefreshPage(Word self, Word a1) { return callVia<s32>(k3_00621C60, game::exe::fn::other::BSP_RewardsScreen_RefreshPage, self, {a1}); }
inline RewardsScoreRow* STL_Copy_RewardsScoreRow(Word a1, Word a2, Word a3) { return callVia<RewardsScoreRow*>(k3_00622990, game::exe::fn::other::STL_Copy_RewardsScoreRow_00622990, 0, {a1, a2, a3}); }
inline s32 function_624330(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00624330, game::exe::fn::other::fn_624330, self, edx_, {a1, a2, a3, a4}); }
inline bool STL_UninitFillN_RewardsRecord10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<bool>(k3_00624400, game::exe::fn::app::STL_UninitFillN_RewardsRecord10_00624400, self, edx_, {a1, a2, a3, a4}); }
}
}
