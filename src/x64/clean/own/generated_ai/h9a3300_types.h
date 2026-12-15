#pragma once
#include "../auto/auto_support.h"

namespace game::h9a3300 {
#pragma pack(push, 1)
struct BotApproachDepthCharge;
struct EntityPose;
struct Object_3;

struct BotApproachDepthCharge {
    u8 unknown_0[0x4];
    Ref<EntityPose> dropBalance2c;
    u8 unknown_8[0x5C];
    float field_64;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x68);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    s32 field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_3 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
