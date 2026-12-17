#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_condition_turn_to_test {
#pragma pack(push, 1)
struct BotConditionTurnTo;
struct EntityPose;

struct BotConditionTurnTo {
    u8 unknown_0[0x18];
    Ref<EntityPose> entityPose_18;
    float field_1C;
    u8 unknown_20[0x4];
    float field_24;
    float field_28;
};
static_assert(sizeof(BotConditionTurnTo) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
#pragma pack(pop)
}
