#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "x_live_stat_records_insertion_sort_types.h"

namespace game::shared_containers_x_live_stat_records_insertion_sort {

namespace exe {
inline s32 XLiveStatRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_00992F60, game::exe::fn::network::BSP_XLiveStatRecord_Assign, self, {a1}); }
inline s32 XLiveStatRecord_MoveRangeUp(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009930A0, game::exe::fn::network::fn_9930A0, 0, {a1, a2, a3}); }
inline s32 XLiveStatRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_009934D0, game::exe::fn::network::BSP_XLiveStatRecord_CopyConstruct, self, {a1}); }
}
}
