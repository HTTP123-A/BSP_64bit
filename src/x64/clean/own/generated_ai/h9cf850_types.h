#pragma once
#include "../auto/auto_support.h"

namespace game::h9cf850 {
#pragma pack(push, 1)
struct BotStateRegistry;
struct LandSharedState;
struct BotTaskTakeoff;

struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandSharedState) == 0x4);
struct BotTaskTakeoff {
    s32 field_0;
    u8 unknown_4[0x38];
    BotStateRegistry field_3C;
    u8 unknown_40[0x10];
    LandSharedState field_50;
    u8 unknown_54[0x24];
    LandSharedState field_78;
    u8 unknown_7C[0x1C];
    LandSharedState field_98;
    u8 unknown_9C[0x24];
    LandSharedState field_C0;
};
static_assert(sizeof(BotTaskTakeoff) == 0xC4);
#pragma pack(pop)
}
