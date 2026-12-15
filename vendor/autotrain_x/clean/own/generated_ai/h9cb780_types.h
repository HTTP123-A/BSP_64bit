#pragma once
#include "../auto/auto_support.h"

namespace game::h9cb780 {
#pragma pack(push, 1)
struct BotStateStrafeGoAway;
struct Object_2;
struct EntityPose;

struct BotStateStrafeGoAway {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x14];
    float field_1C;
};
static_assert(sizeof(BotStateStrafeGoAway) == 0x20);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
};
static_assert(sizeof(Object_2) == 0x8);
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
