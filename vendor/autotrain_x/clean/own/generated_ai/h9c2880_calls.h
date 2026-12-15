#pragma once
#include "h9c2880_types.h"

namespace game::h9c2880 {
constexpr u32 kTable_BotApproachMoveTo = 0xD209CC;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return call<s32>(0x4116D0, self); }
inline s32 TargetObserver_Destruct(Word self) { return call<s32>(0x42BCA0, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return call<s32>(0x6CDD70, self); }
inline void LandSharedState_Destroy(Word self) { call<void>(0x7B45F0, self, {}); }
}
}
