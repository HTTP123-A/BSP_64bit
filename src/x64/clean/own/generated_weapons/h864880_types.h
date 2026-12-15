#pragma once
#include "../auto/auto_support.h"

namespace game::h864880 {
#pragma pack(push, 1)
struct Matrix;
struct Vector3f;
struct GunneryTargetRecord;
struct EntityPose;
struct Observer;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct GunneryTargetRecord {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    Ref<EntityPose> entityPose_18;
    Ref<Observer> observer_1C;
    Matrix field_20;
    u8 unknown_24[0x2C];
    float field_50;
    float field_54;
    float field_58;
    u8 unknown_5C[0x4];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    Vector3f field_74;
    float field_80;
    float field_84;
};
static_assert(sizeof(GunneryTargetRecord) == 0x88);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x288];
    s32 field_390;
};
static_assert(sizeof(EntityPose) == 0x394);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_8 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_7 {
    u8 items_0[8];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    u8 unknown_0[0x88];
    float field_88;
};
static_assert(sizeof(Object_9) == 0x8C);
#pragma pack(pop)
}
