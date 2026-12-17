#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_rocket_update {
#pragma pack(push, 1)
struct Unit;
struct PilotControl;
struct Target;
struct GameTuning;
struct BotApproachTargetRef;
struct BotApproachRocket;
struct Unit {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    Vec3 place;
};
static_assert(sizeof(Unit) == 0x108);
struct PilotControl {
    u32 vtable;
};
static_assert(sizeof(PilotControl) == 0x4);
struct Target {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Target) == 0x60);
struct GameTuning {
    u8 unknown_0[0x664];
    float field_664;
};
static_assert(sizeof(GameTuning) == 0x668);
struct BotApproachTargetRef {
    u32 field_0;
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachRocket {
    u8 unknown_0[0x4];
    Ref<Unit> unit;
    u8 unknown_8[0x4];
    Ref<PilotControl> pilotControl;
    u8 unknown_10[0x34];
    float seconds;
    u8 unknown_48[0x4];
    u8 inRange;
    u8 unknown_4D[0x3];
    float distance;
    float flatDistance;
    BotApproachTargetRef targetRef;
    u8 unknown_5C[0x14];
    Ref<Target> target;
    u8 unknown_74[0x58];
    float checkEvery;
    float nextCheck;
    s32 rocket;
};
static_assert(sizeof(BotApproachRocket) == 0xD8);
#pragma pack(pop)
}
