// xai9b5760y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b5760y {
#pragma pack(push, 1)
struct PilotBot;
struct BotApproachLevelBomb;
struct Object_3;
struct Object_4;
struct Object_5;
struct PilotCommand;
struct Object_7;
struct Object_8;
struct Bot;
struct BotStateDiveBombGoAway;
struct Object_11;

struct PilotBot {
    Ref<Object_4> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachLevelBomb {
    u8 unknown_0[0x4];
    PilotBot rounds2c;
    u8 unknown_8[0x10];
    s32 dropAltB0;
    u32 attackDistB4;
};
static_assert(sizeof(BotApproachLevelBomb) == 0x20);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u32 field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_3) == 0x28);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x90];
    float field_B0;
    u8 unknown_B4[0x8];
    float field_BC;
};
static_assert(sizeof(Object_4) == 0xC0);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct PilotCommand {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x13];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_7 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x674];
    float field_674;
};
static_assert(sizeof(Object_8) == 0x678);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct BotStateDiveBombGoAway {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
    u8 unknown_8[0x10];
    u32 field_18;
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(BotStateDiveBombGoAway) == 0x24);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0xAC];
    s32 field_BC;
};
static_assert(sizeof(Object_11) == 0xC0);
#pragma pack(pop)
}
