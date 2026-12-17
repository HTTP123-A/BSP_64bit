#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_dogfight_aim_enter {
#pragma pack(push, 1)
struct BotTaskDogfight;
struct Object_2;
struct Object_3;

struct BotTaskDogfight {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 unknown_26[0x2];
};
static_assert(sizeof(BotTaskDogfight) == 0x28);
struct Object_2 {
    u8 unknown_0[0x14];
    Ref<Object_3> field_14;
    u8 unknown_18[0xC];
    float field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct Object_3 {
    u8 unknown_0[0x20C];
    float field_20C;
    float field_210;
};
static_assert(sizeof(Object_3) == 0x214);
#pragma pack(pop)
}
