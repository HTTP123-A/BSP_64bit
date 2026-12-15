#pragma once
#include "../auto/auto_support.h"

namespace game::h9a2440 {
#pragma pack(push, 1)
struct ObservedOwnerBase;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotApproachCloseToShip;

struct ObservedOwnerBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObservedOwnerBase) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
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
struct BotApproachCloseToShip {
    s32 field_0;
    u8 unknown_4[0x28];
    ObservedOwnerBase field_2C;
    u8 unknown_30[0x20];
    BotStateRegistry field_50;
    u8 unknown_54[0x10];
    LandMoveToState field_64;
    u8 unknown_68[0x38];
    LandFollowState followed;
    u8 unknown_BC[0x7C];
    LandSharedState field_138;
};
static_assert(sizeof(BotApproachCloseToShip) == 0x150);
#pragma pack(pop)
}
