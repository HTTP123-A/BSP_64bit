#pragma once
#include "../auto/auto_support.h"

namespace game::h9c5180 {
#pragma pack(push, 1)
struct Unit;
struct PlaneClass;
struct Settings;
struct PilotCommand;
struct BotTask;
struct BotTaskDiveBomb;
struct Unit {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0xB5C];
    float field_C64;
};
static_assert(sizeof(Unit) == 0xC68);
struct PlaneClass {
    u8 unknown_0[0x1EC];
    float steepestDive;
};
static_assert(sizeof(PlaneClass) == 0x1F0);
struct Settings {
    u8 unknown_0[0x40];
    float field_40;
    float field_44;
    float field_48;
};
static_assert(sizeof(Settings) == 0x4C);
struct PilotCommand {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x1F];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    u8 unknown_2DC[0xC];
    float field_2E8;
};
static_assert(sizeof(PilotCommand) == 0x2EC);
struct BotTask {
    u8 unknown_0[0x4];
    Ref<Unit> unit;
    Ref<PlaneClass> planeClass;
    u8 unknown_C[0x8];
    Ref<Settings> settings;
    Ref<PilotCommand> command;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 unknown_30[0x74];
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x20];
    s32 field_CC;
    u8 unknown_D0[0x8];
    Vec3 glideStart;
};
static_assert(sizeof(BotTask) == 0xE4);
struct BotTaskDiveBomb {
    u8 unknown_0[0x4];
    Ref<BotTask> task;
    u8 unknown_8[0x10];
    u8 finished;
    u8 unknown_19[0x3];
    float releaseWait;
    float field_20;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x24);
#pragma pack(pop)
}
