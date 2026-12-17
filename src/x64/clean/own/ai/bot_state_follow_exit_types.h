#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_follow_exit {
#pragma pack(push, 1)
struct BotStateFollow;
struct Object_2;
struct Object_3;
struct Plane;

struct BotStateFollow {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(BotStateFollow) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Plane> plane_4;
    u8 unknown_8[0x14];
    Ref<Object_3> field_1C;
};
static_assert(sizeof(Object_2) == 0x20);
struct Object_3 {
    u8 unknown_0[0x4C];
    float field_4C;
};
static_assert(sizeof(Object_3) == 0x50);
struct Plane {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Plane) == 0x4);
#pragma pack(pop)
}
