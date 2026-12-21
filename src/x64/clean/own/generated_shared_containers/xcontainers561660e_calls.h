#pragma once
#include "../generated_shared_layouts/xlayout561660e_calls.h"

namespace game::xlayout561660e::exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline LeaderboardRow* LeaderboardRow_Assign(Word self, Word a1) { return callVia<LeaderboardRow*>(k3_005625A0, game::exe::fn::other::BSP_LeaderboardRow_Assign, self, {a1}); }
}
