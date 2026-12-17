#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_kamikaze_distance_to_aim_point {
#pragma pack(push, 1)
struct BotApproachKamikaze;
struct EntityPose;

struct BotApproachKamikaze {
    u8 unknown_0[0x4];
    Ref<EntityPose> profile;
};
static_assert(sizeof(BotApproachKamikaze) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
#pragma pack(pop)
}
