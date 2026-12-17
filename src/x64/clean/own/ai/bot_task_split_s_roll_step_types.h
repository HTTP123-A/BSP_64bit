#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_split_s_roll_step {
#pragma pack(push, 1)
struct BotTaskSplitS;
struct Object_2;
struct Object_3;

struct BotTaskSplitS {
    u8 unknown_0[0x294];
    float field_294;
    u8 field_298;
    u8 unknown_299[0x37];
    s32 field_2D0;
    u8 unknown_2D4[0x20];
    Ref<Object_3> field_2F4;
    Ref<Object_2> field_2F8;
};
static_assert(sizeof(BotTaskSplitS) == 0x2FC);
struct Object_2 {
    u8 unknown_0[0x1A8];
    float field_1A8;
    u8 unknown_1AC[0x10];
    float field_1BC;
};
static_assert(sizeof(Object_2) == 0x1C0);
struct Object_3 {
    u8 unknown_0[0xC64];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Object_3) == 0xC6C);
#pragma pack(pop)
}
