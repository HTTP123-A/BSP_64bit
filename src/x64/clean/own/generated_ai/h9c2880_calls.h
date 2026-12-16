#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c2880_types.h"

namespace game::h9c2880 {
constexpr u32 kTable_BotApproachMoveTo = game::exe::var::rdata::rdata_D209CC;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, game::exe::fn::other::BSP_BotStateRegistry_Destroy, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, game::exe::fn::followObserverMember::destroy, self); }
inline void LandSharedState_Destroy(Word self) { callVia<void>(k3_007B45F0, game::exe::fn::other::BSP_LandSharedState_Destroy, self, {}); }
}
}
