#pragma once
#include "../auto/auto_support.h"

namespace game::h9bfee0 {
#pragma pack(push, 1)
struct Vector3f;
struct BotStateFollow;
struct Math;
struct Circle2D;
struct Object_5;
struct Vector2f;
struct Object_7;
struct Object_9;
struct Matrix;
struct PlaneFlightController;
struct EntityPose;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;

struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct BotStateFollow {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    u8 unknown_8[0x24];
    Ref<EntityPose> entityPose_2C;
    Vector3f field_30;
    u8 unknown_3C[0x8];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    Ref<Object_12> field_6C;
    u8 unknown_70[0x15];
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
};
static_assert(sizeof(BotStateFollow) == 0x8C);
struct Math {
    float field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct Circle2D {
    float field_0;
    float field_4;
};
static_assert(sizeof(Circle2D) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector2f) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_9 {
    u8 unknown_0[0x24];
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct PlaneFlightController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_9 world;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x99C];
    PlaneFlightController field_AB0;
};
static_assert(sizeof(EntityPose) == 0xAB4);
struct Object_12 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
    u8 unknown_14[0x28];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(Object_12) == 0x4C);
struct Object_13 {
    u8 unknown_0[0x18C];
    float field_18C;
    u8 unknown_190[0xE0];
    float field_270;
};
static_assert(sizeof(Object_13) == 0x274);
struct Object_14 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x210];
    float field_210;
};
static_assert(sizeof(Object_15) == 0x214);
#pragma pack(pop)
}
