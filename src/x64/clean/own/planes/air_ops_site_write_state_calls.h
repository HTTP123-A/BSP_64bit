#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "air_ops_site_write_state_types.h"

namespace game::planes_air_ops_site_write_state {
namespace exe {
inline s32 FollowObserverMember_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006CE8A0, game::exe::fn::other::BSP_FollowObserverMember_CopyConstruct, self, {a1}); }
inline void SaveWriter_WriteObserverRef_placed(Word self, Word a1, Word a2, const void* observer) { callPlaced(game::exe::fn::other::BSP_SaveWriter_WriteObserverRef, {{&Cpu::ecx, self}}, {a1, a2}, observer); }
}
}
