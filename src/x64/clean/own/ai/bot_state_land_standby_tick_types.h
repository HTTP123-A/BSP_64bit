#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_state_land_standby_tick {
#pragma pack(push, 1)
struct BotApproach;
struct BotApproachLand;
struct Object_3;
struct Object_4;
struct EntityPose;
struct Object_6;
struct PlaneClass;
struct PilotCommand;
struct Object_9;
struct Bot;

struct BotApproach {
    Ref<Object_4> field_0;
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachLand {
    u8 unknown_0[0x4];
    BotApproach field_4;
};
static_assert(sizeof(BotApproachLand) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<PlaneClass> planeClass_8;
    u8 unknown_C[0xC];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x18];
    Vec3 field_38;
    u8 field_44;
    u8 unknown_45[0x3];
    s32 field_48;
    float field_4C;
    u8 unknown_50[0x10];
    float field_60;
};
static_assert(sizeof(Object_4) == 0x64);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x434];
    Ref<Object_6> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_6 {
    u8 unknown_0[0x1F0];
    float field_1F0;
};
static_assert(sizeof(Object_6) == 0x1F4);
struct PlaneClass {
    u8 unknown_0[0x190];
    float travelSpeed;
};
static_assert(sizeof(PlaneClass) == 0x194);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_9 {
    u8 unknown_0[0x66C];
    float field_66C;
};
static_assert(sizeof(Object_9) == 0x670);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
#pragma pack(pop)
}
