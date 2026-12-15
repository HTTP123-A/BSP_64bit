#pragma once
#include "../auto/auto_support.h"

namespace game::h7b5430 {
#pragma pack(push, 1)
struct PilotBot;
struct BotApproachRocket;
struct Matrix;
struct EntityPose;
struct BotCommand;
struct BotStateRocketAim;
struct Object_8;
struct Bot;

struct PilotBot {
    Ref<BotApproachRocket> botApproachRocket_0;
};
struct BotStateRocketAim {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    bool noRocket;
    bool tooNear;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(BotStateRocketAim) == 0x20);
struct BotApproachRocket {
    u8 unknown_0[0x4];
    Ref<EntityPose> unit;
    u8 unknown_8[0xC];
    Ref<Object_8> field_14;
    Ref<BotCommand> command;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x18];
    float field_38;
    float field_3C;
    u8 unknown_40[0x8];
    float field_48;
    u8 unknown_4C[0x24];
    s32 field_70;
    u8 unknown_74[0x60];
    s32 field_D4;
};
static_assert(sizeof(BotApproachRocket) == 0xD8);
struct BotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x10];
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(BotCommand) == 0x2DC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0x18];
    u32 unknown_18;
    u8 unknown_1C[0x2C];
    float field_48;
    u8 unknown_4C[0x7C];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_8 {
    u8 unknown_0[0x108];
    float field_108;
    float field_10C;
    float field_110;
};
static_assert(sizeof(Object_8) == 0x114);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
#pragma pack(pop)
}
