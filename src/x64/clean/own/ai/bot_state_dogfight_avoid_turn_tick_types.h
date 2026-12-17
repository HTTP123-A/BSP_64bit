#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_dogfight_avoid_turn_tick {
#pragma pack(push, 1)
struct BotTaskDogfight;
struct Object_2;
struct Object_3;
struct Object_4;

struct BotTaskDogfight {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    u8 unknown_8[0x14];
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(BotTaskDogfight) == 0x28);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0xC];
    Ref<Object_2> field_18;
    u8 unknown_1C[0xDC];
    float field_F8;
    float field_FC;
    u8 unknown_100[0x190];
    float field_290;
    u8 field_294;
    u8 unknown_295[0x7];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x1B];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
};
static_assert(sizeof(Object_2) == 0x2D4);
struct Object_3 {
    u8 unknown_0[0x1E4];
    float field_1E4;
};
static_assert(sizeof(Object_3) == 0x1E8);
struct Object_4 {
    u8 unknown_0[0xC68];
    float field_C68;
};
static_assert(sizeof(Object_4) == 0xC6C);
#pragma pack(pop)
}
