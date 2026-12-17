#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_level_bomb_go_away_enter {
#pragma pack(push, 1)
struct BotApproachLevelBomb;
struct Object_2;
struct Object_3;
struct Unit;

struct BotApproachLevelBomb {
    u8 unknown_0[0x4];
    Ref<Object_3> rounds2c;
    u8 unknown_8[0x10];
    float dropAltB0;
    float attackDistB4;
};
static_assert(sizeof(BotApproachLevelBomb) == 0x20);
struct Object_2 {
    u8 unknown_0[0x450];
    float field_450;
};
static_assert(sizeof(Object_2) == 0x454);
struct Object_3 {
    u8 unknown_0[0x24];
    float field_24;
    u8 unknown_28[0x20];
    Ref<Unit> unit_48;
};
static_assert(sizeof(Object_3) == 0x4C);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
