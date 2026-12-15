#pragma once
#include "../auto/auto_support.h"

namespace game::h9a8b20 {
#pragma pack(push, 1)
struct EntityPose;
struct PlaneClass;
struct Settings;
struct PilotCommand;
struct BotApproachDogfight;
struct BotStateDogfightManeuver;
struct GameTuning;
struct Game;
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
    u8 unknown_108[0x8AC];
    float groundBelow;
    u8 unknown_9B8[0x2AC];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct PlaneClass {
    u32 field_0;
};
static_assert(sizeof(PlaneClass) == 0x4);
struct Settings {
    u8 unknown_0[0x230];
    float field_230;
};
static_assert(sizeof(Settings) == 0x234);
struct PilotCommand {
    u8 unknown_0[0x268];
    u32 field_268;
    u8 unknown_26C[0xC];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x1F];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct BotApproachDogfight {
    u8 unknown_0[0x4];
    Ref<EntityPose> unit;
    Ref<PlaneClass> planeClass;
    u8 unknown_C[0x8];
    Ref<Settings> settings;
    Ref<PilotCommand> command;
    u8 unknown_1C[0xB8];
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x1C];
    u32 flags;
};
static_assert(sizeof(BotApproachDogfight) == 0x104);
struct BotStateDogfightManeuver {
    u8 unknown_0[0x4];
    Ref<BotApproachDogfight> approach;
    u8 unknown_8[0x10];
    s32 phase;
    float roll;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float pitch;
    float field_34;
    float field_38;
    u8 field_3C;
    u8 unknown_3D[0x3];
};
static_assert(sizeof(BotStateDogfightManeuver) == 0x40);
struct GameTuning {
    u8 unknown_0[0x210];
    float field_210;
};
static_assert(sizeof(GameTuning) == 0x214);
struct Game {
    u32 field_0;
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
