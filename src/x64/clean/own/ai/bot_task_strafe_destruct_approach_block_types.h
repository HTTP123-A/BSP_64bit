#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_strafe_destruct_approach_block {
#pragma pack(push, 1)
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskStrafe;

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
struct BotTaskStrafe {
    u8 unknown_0[0x58];
    CallbackOwner field_58;
    u8 unknown_5C[0x78];
    BotStateRegistry field_D4;
    u8 unknown_D8[0x10];
    LandMoveToState field_E8;
    u8 unknown_EC[0x38];
    LandSharedState field_124;
    u8 unknown_140[0x7C];
    LandSharedState field_1BC;
    u8 unknown_1D8[0x7C];
    LandSharedState field_254;
    u8 unknown_270[0x8];
    LandSharedState field_278;
    u8 unknown_294[0x4];
    LandSharedState field_298;
    u8 unknown_2B4[0x2C];
    LandSharedState field_2E0;
};
static_assert(sizeof(BotTaskStrafe) == 0x2FC);
#pragma pack(pop)
}
