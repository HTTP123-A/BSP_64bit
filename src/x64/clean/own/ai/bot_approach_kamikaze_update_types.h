#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_kamikaze_update {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachKamikaze;
struct Vector3;
struct Object_4;
struct Object_5;
struct EntityPose;

struct BotApproachTargetRef {
    u8 unknown_0[0x18];
    Ref<Object_5> field_18;
    u8 unknown_1C[0x25];
    u8 field_41;
    u8 unknown_42[0x2];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(BotApproachTargetRef) == 0x54);
struct BotApproachKamikaze {
    u8 unknown_0[0x4];
    Ref<EntityPose> profile;
    u8 unknown_8[0x14];
    Ref<Object_4> field_1C;
    u8 unknown_20[0x28];
    float field_48;
    u8 unknown_4C[0x8];
    float field_54;
    s32 field_58;
    u8 field_5C;
    u8 field_5D;
    u8 unknown_5E[0x2];
    float field_60;
    u8 unknown_64[0x4];
    BotApproachTargetRef field_68;
};
static_assert(sizeof(BotApproachKamikaze) == 0xBC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x34];
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_4) == 0x3C);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
#pragma pack(pop)
}
