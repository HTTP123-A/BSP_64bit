#pragma once
#include "h9a2440_types.h"

namespace game::h9a2440 {
constexpr u32 kTable_BotApproachCloseToShip = 0xD1F470;   // table of functions
namespace exe {
inline s32 BotStateRegistry_Destroy(Word self) { return call<s32>(0x4116D0, self); }
inline s32 ObservedOwnerBase_Destroy(Word self) { return call<s32>(0x64A610, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return call<s32>(0x6CDD70, self); }
inline void LandSharedState_Destroy(Word self) { call<void>(0x7B45F0, self, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
}
}
