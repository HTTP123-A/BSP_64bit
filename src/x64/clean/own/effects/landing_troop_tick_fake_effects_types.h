#pragma once
#include "../auto/auto_support.h"

namespace game::effects_landing_troop_tick_fake_effects {
#pragma pack(push, 1)
struct Object_2;
struct LandingTroop;
struct Object_3;
struct PointEffect;
struct Object_5;
struct Matrix;
struct Soldier;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct EntityPose;
struct Object_18;
struct Object_19;
struct Object_20;
struct Camera;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LandingTroop {
    u8 speed[4];
    u8 unknown_4[0x20];
    float field_24;
    u8 unknown_28[0x18];
    float field_40;
};
static_assert(sizeof(LandingTroop) == 0x44);
struct Object_3 {
    Ref<Soldier> soldier_0;
    Ref<Object_5> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct PointEffect {
    Ref<Object_10> field_0;
    float field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    float field_20;
    Ref<LandingTroop> landingTroop_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(PointEffect) == 0x38);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_5) == 0x40);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Soldier {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x34];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x6B];
    Ref<Object_13> model;
};
static_assert(sizeof(Soldier) == 0x17C);
struct Object_8 {
    Ref<Object_8> field_0;
    u8 unknown_4[0x4];
    Ref<Object_11> field_8;
    Ref<Soldier> soldier_C;
    u8 unknown_10[0x8];
    Ref<Object_9> field_18;
    u8 unknown_1C[0x18];
    s32 field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_8) == 0x40);
struct Object_9 {
    u8 unknown_0[0x28];
    float field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<Object_18> field_8;
    s32 field_C;
    u8 unknown_10[0x4C];
    Object_12 field_5C;
};
static_assert(sizeof(Object_11) == 0x68);
struct Object_13 {
    u8 unknown_0[0x160];
    Ref<Object_14> field_160;
};
static_assert(sizeof(Object_13) == 0x164);
struct Object_14 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_15) == 0x110);
struct Object_16 {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera_19FC;
    u8 unknown_1A00[0x4D4];
    Ref<Object_15> field_1ED4;
};
static_assert(sizeof(Object_16) == 0x1ED8);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_18 {
    u8 items_0[1];
};
static_assert(sizeof(Object_18) == 0x1);
struct Object_19 {
    Ref<Soldier> soldier_0;
    u8 unknown_4[0x8];
    float field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
#pragma pack(pop)
}
