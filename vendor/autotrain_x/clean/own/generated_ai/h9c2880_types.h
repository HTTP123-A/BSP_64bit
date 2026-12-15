#pragma once
#include "../auto/auto_support.h"

namespace game::h9c2880 {
#pragma pack(push, 1)
struct TargetObserver;
struct BotStateRegistry;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskMoveTo;

struct TargetObserver {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TargetObserver) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x18];
};
static_assert(sizeof(LandSharedState) == 0x18);
struct LandFollowState {
    LandSharedState shared;
    FollowObserverMember observer;
};
static_assert(sizeof(LandFollowState) == 0x1C);
struct BotTaskMoveTo {
    s32 field_0;
    u8 unknown_4[0x2C];
    TargetObserver field_30;
    u8 unknown_34[0x3C];
    BotStateRegistry field_70;
    u8 unknown_74[0x10];
    LandSharedState field_84;
    LandFollowState followed;
    u8 unknown_B8[0x7C];
    LandSharedState field_134;
};
static_assert(sizeof(BotTaskMoveTo) == 0x14C);
#pragma pack(pop)
}
