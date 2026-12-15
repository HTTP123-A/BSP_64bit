#pragma once
#include "../auto/auto_support.h"

namespace game::h9cbb30 {
#pragma pack(push, 1)
struct BotStateStrafeGoAway;
struct Object_2;
struct BotApproachStrafe;
struct BotTask;
struct Object_5;
struct BotCondition;
struct Object_7;
struct Bot;

struct BotStateStrafeGoAway {
    u8 unknown_0[0x4];
    Ref<BotApproachStrafe> botApproachStrafe_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(BotStateStrafeGoAway) == 0x48);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct BotApproachStrafe {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u8 unknown_8[0x8];
    Ref<BotTask> botTask_10;
    u8 unknown_14[0x4];
    Ref<BotTask> field_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x14];
    float field_34;
    u8 unknown_38[0xC];
    float field_44;
};
static_assert(sizeof(BotApproachStrafe) == 0x48);
struct BotTask {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(BotTask) == 0x2DC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct BotCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotCondition) == 0x4);
struct Object_7 {
    u8 unknown_0[0x674];
    float field_674;
};
static_assert(sizeof(Object_7) == 0x678);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
#pragma pack(pop)
}
