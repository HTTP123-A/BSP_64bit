#pragma once
#include "../auto/auto_support.h"

namespace game::h9bcb70 {
#pragma pack(push, 1)
struct BotStateRegistry;
struct FollowObserverMember;
struct LandSharedState;
struct BotApproachMoveOnPath;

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
struct BotApproachMoveOnPath {
    s32 field_0;
    u8 unknown_4[0x3C];
    BotStateRegistry field_40;
    u8 unknown_44[0x10];
    LandSharedState field_54;
    LandFollowState followed;
    u8 unknown_88[0x7C];
    LandSharedState field_104;
};
static_assert(sizeof(BotApproachMoveOnPath) == 0x11C);
#pragma pack(pop)
}
