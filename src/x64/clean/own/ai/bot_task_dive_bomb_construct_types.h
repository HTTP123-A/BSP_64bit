#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_dive_bomb_construct {
#pragma pack(push, 1)
struct Object_2;
struct BotTaskDiveBomb;
struct Unit;

struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotTaskDiveBomb {
    s32 side18;
    u8 unknown_4[0x30C];
    Ref<Object_2> field_310;
    u8 unknown_314[0xE8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0xDC];
    s32 field_4DC;
    u8 unknown_4E0[0x10];
    Object_2 field_4F0;
    u8 unknown_4F4[0x38];
    Object_2 field_52C;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x530);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
