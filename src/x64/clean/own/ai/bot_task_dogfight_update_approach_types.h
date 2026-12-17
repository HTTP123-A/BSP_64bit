#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_task_dogfight_update_approach {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotTaskDogfight;
struct Vector3;
struct Object_4;
struct Object_5;
struct Matrix;
struct EntityPose;
struct Object_8;
struct Vector3f;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotTaskDogfight {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0xC];
    Ref<Object_5> field_14;
    u8 unknown_18[0xC];
    float field_24;
    u8 unknown_28[0x4];
    BotApproachTargetRef field_2C;
    u8 unknown_30[0x40];
    float field_70;
    u8 unknown_74[0x40];
    Ref<Object_4> field_B4;
    u8 unknown_B8[0x14];
    s32 field_CC;
    u8 field_D0;
    u8 unknown_D1[0x3];
    float field_D4;
    float field_D8;
    u8 unknown_DC[0x8];
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
};
static_assert(sizeof(BotTaskDogfight) == 0x100);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_4) == 0x64);
struct Object_5 {
    u8 unknown_0[0x230];
    float field_230;
};
static_assert(sizeof(Object_5) == 0x234);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_8 {
    u8 unknown_0[0x644];
    float field_644;
};
static_assert(sizeof(Object_8) == 0x648);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
#pragma pack(pop)
}
