#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_dogfight_maneuver_expire {
#pragma pack(push, 1)
struct BotStateDogfightManeuver;
struct Object_2;
struct Unit;
struct Object_4;

struct BotStateDogfightManeuver {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    u8 unknown_1C[0x18];
    float field_34;
};
static_assert(sizeof(BotStateDogfightManeuver) == 0x38);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
    u8 unknown_8[0xC];
    Ref<Object_4> field_14;
    u8 unknown_18[0xC];
    float field_24;
    u8 unknown_28[0x8C];
    Ref<Unit> unit_B4;
};
static_assert(sizeof(Object_2) == 0xB8);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_4 {
    u8 unknown_0[0x20C];
    float field_20C;
    u8 unknown_210[0x8];
    float field_218;
};
static_assert(sizeof(Object_4) == 0x21C);
#pragma pack(pop)
}
