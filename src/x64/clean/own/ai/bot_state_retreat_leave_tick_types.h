#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_retreat_leave_tick {
#pragma pack(push, 1)
struct PilotBot;
struct BotApproachRetreat;
struct Object_3;
struct PilotCommand;
struct Object_5;
struct Object_6;
struct Bot;

struct PilotBot {
    Ref<Object_3> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachRetreat {
    u8 unknown_0[0x4];
    PilotBot field_4;
};
static_assert(sizeof(BotApproachRetreat) == 0x8);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
    u8 unknown_C[0xC];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    u8 unknown_30[0x28];
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_3) == 0x60);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x8];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_5 {
    u8 unknown_0[0x190];
    float field_190;
};
static_assert(sizeof(Object_5) == 0x194);
struct Object_6 {
    u8 unknown_0[0x66C];
    float field_66C;
};
static_assert(sizeof(Object_6) == 0x670);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
#pragma pack(pop)
}
