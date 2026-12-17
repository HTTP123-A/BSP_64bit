#pragma once
#include "../auto/auto_support.h"

namespace game::ai_pilot_bot_command_heading_to_point {
#pragma pack(push, 1)
struct PilotBot;
struct Object_2;
struct EntityPose;
struct Object_4;

struct PilotBot {
    Ref<Object_2> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x10];
    Ref<Object_4> field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_4 {
    u8 unknown_0[0x2C0];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
};
static_assert(sizeof(Object_4) == 0x2D0);
#pragma pack(pop)
}
