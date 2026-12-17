#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_steer_to_point {
#pragma pack(push, 1)
struct BotApproach;
struct Object_2;
struct Object_3;
struct EntityPose;
struct Object_5;

struct BotApproach {
    Ref<Object_3> field_0;
};
static_assert(sizeof(BotApproach) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x10];
    Ref<Object_5> field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_5 {
    u8 unknown_0[0x2C0];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
};
static_assert(sizeof(Object_5) == 0x2D0);
#pragma pack(pop)
}
