#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_rocket_destroy_states {
#pragma pack(push, 1)
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskRocket;

struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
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
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct BotTaskRocket {
    u8 unknown_0[0x58];
    CallbackOwner field_58;
    u8 unknown_5C[0x7C];
    BotStateRegistry field_D8;
    u8 unknown_DC[0x10];
    LandMoveToState field_EC;
    u8 unknown_F0[0x38];
    LandSharedState field_128;
    u8 unknown_144[0x7C];
    LandSharedState field_1C0;
    u8 unknown_1DC[0x7C];
    LandSharedState field_258;
    u8 unknown_274[0x8];
    LandSharedState field_27C;
    u8 unknown_298[0x4];
    LandSharedState field_29C;
    u8 unknown_2B8[0x34];
    LandSharedState field_2EC;
};
static_assert(sizeof(BotTaskRocket) == 0x308);
#pragma pack(pop)
}
