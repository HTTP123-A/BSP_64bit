#pragma once
#include "../generated_shared_layouts/xlayout562e60e_calls.h"

namespace game::xlayout562e60e::exe {
inline s32 LeaderboardRow_Assign(Word self, Word a1) { return callVia<s32>(k3_005625A0, game::exe::fn::other::BSP_LeaderboardRow_Assign, self, {a1}); }
inline s32 function_562C80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00562C80, game::exe::fn::other::fn_562C80, self, edx_, {a1, a2, a3, a4}); }
}
