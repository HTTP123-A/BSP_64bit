#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9c2880_types.h"

namespace game::h9c2880 {
constexpr u32 kTable_BotApproachMoveTo = 0xD209CC;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline void LandSharedState_Destroy(Word self) { callVia<void>(k3_007B45F0, 0x7B45F0, self, {}); }
}
}
