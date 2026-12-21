#pragma once
#include "../generated_shared_layouts/xlayout993b20e_calls.h"

namespace game::xlayout993b20e::exe {
inline XLiveStatsBlock* function_993B70(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<XLiveStatsBlock*>(k3_00993B70, game::exe::fn::network::fn_993B70, self, {a1, a2, a3, a4, a5}); }
inline s32 SessionRecord_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00571AF0, game::exe::fn::network::BSP_SessionRecord_DestroyRange, self, edx_, {a1, a2}); }
inline s32 OnlinePlayerInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_006883B0, game::exe::fn::other::BSP_OnlinePlayerInfo_Assign, self, {a1}); }
}
