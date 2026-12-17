#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_circle_steer {
#pragma pack(push, 1)
struct BotApproach;
struct Circle2D;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct EntityPose;
struct GameTuning;
struct Object_9;

struct BotApproach {
    Ref<Object_6> field_0;
};
static_assert(sizeof(BotApproach) == 0x4);
struct Circle2D {
    float field_0;
    float field_4;
};
static_assert(sizeof(Circle2D) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    u32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x10];
    Ref<Object_9> field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x238];
    float field_340;
};
static_assert(sizeof(EntityPose) == 0x344);
struct GameTuning {
    u8 unknown_0[0x5DC];
    float pilotGeneralMoveCircleMinAngle;
    float pilotGeneralMoveCircleMaxAngle;
    float pilotGeneralMoveCircleFollowedDist;
};
static_assert(sizeof(GameTuning) == 0x5E8);
struct Object_9 {
    u8 unknown_0[0x2C0];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
};
static_assert(sizeof(Object_9) == 0x2D0);
#pragma pack(pop)
}
