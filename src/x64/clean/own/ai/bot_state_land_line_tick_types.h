#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_land_line_tick {
#pragma pack(push, 1)
struct Unit;
struct PlaneClass;
struct PilotCommand;
struct Bot;
struct BotTask;
struct GameTuning;
struct PilotBot;
struct BotApproachLand;
struct Unit {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0x430];
    Ref<PlaneClass> planeClass;
};
static_assert(sizeof(Unit) == 0x53C);
struct PlaneClass {
    u8 unknown_0[0x190];
    float travelSpeed;
};
static_assert(sizeof(PlaneClass) == 0x194);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float speed;
    u8 unknown_2B8[0x8];
    float heading;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
    u8 unknown_44[0x38C];
    Ref<Unit> landingPlace;
};
static_assert(sizeof(Bot) == 0x3D4);
struct BotTask {
    u8 unknown_0[0x4];
    Ref<Unit> unit;
    u8 unknown_8[0x4];
    Ref<Bot> bot;
    u8 unknown_10[0x8];
    Ref<PilotCommand> command;
    Ref<Bot> steering;
    u8 unknown_20[0x1C];
    float field_3C;
    u8 unknown_40[0xC];
    float field_4C;
    u8 unknown_50[0x10];
    float field_60;
};
static_assert(sizeof(BotTask) == 0x64);
struct GameTuning {
    u8 unknown_0[0x66C];
    float field_66C;
};
static_assert(sizeof(GameTuning) == 0x670);
struct PilotBot {
    Ref<BotTask> task;
};
struct BotApproachLand {
    u8 unknown_0[0x4];
    PilotBot pilotBot;
};
static_assert(sizeof(BotApproachLand) == 0x8);
#pragma pack(pop)
}
