#pragma once
#include "../auto/auto_support.h"

namespace game::h9a71e0 {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateDogfightAttackRun;
struct Object_3;
struct EntityPose;
struct PilotCommand;
struct Bot;
struct Object_7;

struct PilotBot {
    Ref<Object_3> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateDogfightAttackRun {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateDogfightAttackRun) == 0x24);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0xB8];
    float field_D8;
    float field_DC;
    float field_E0;
};
static_assert(sizeof(Object_3) == 0xE4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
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
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
    u8 unknown_44[0x350];
    s32 field_394;
};
static_assert(sizeof(Bot) == 0x398);
struct Object_7 {
    u8 unknown_0[0x670];
    float field_670;
};
static_assert(sizeof(Object_7) == 0x674);
#pragma pack(pop)
}
