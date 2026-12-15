#pragma once
#include "h9bcb70_types.h"

namespace game::h9bcb70 {
constexpr u32 kTable_BotApproachMoveOnPath = 0xD20838;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return call<s32>(0x4116D0, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return call<s32>(0x6CDD70, self); }
inline void LandSharedState_Destroy(Word self) { call<void>(0x7B45F0, self, {}); }
}
}
