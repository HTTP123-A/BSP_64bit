#pragma once
#include "../auto/auto_support.h"

namespace game::h9b1420 {
#pragma pack(push, 1)
struct BotStateLandBegin;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct BotApproachLand;
struct PlaneClass;
struct EntityPose;
struct Object_10;
struct Object_11;
struct Object_12;
struct AirOpsHolder;

struct BotStateLandBegin {
    u8 unknown_0[0x4];
    Ref<BotApproachLand> botApproachLand_4;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(BotStateLandBegin) == 0x1C);
struct Object_2 {
    float field_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x8];
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4EC];
    s32 field_4EC;
};
static_assert(sizeof(Object_6) == 0x4F0);
struct BotApproachLand {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<PlaneClass> planeClass_8;
    u8 unknown_C[0xC];
    Ref<Object_11> field_18;
    u8 unknown_1C[0x8];
    float field_24;
    u8 unknown_28[0xC];
    Ref<AirOpsHolder> airOpsHolder_34;
    u8 unknown_38[0x14];
    float field_4C;
    u8 unknown_50[0xC];
    float field_5C;
    u8 unknown_60[0x2C];
    float field_8C;
    float field_90;
    float field_94;
    u8 unknown_98[0xC];
    float field_A4;
    float field_A8;
};
static_assert(sizeof(BotApproachLand) == 0xAC);
struct PlaneClass {
    u8 unknown_0[0x1EC];
    float field_1EC;
    float field_1F0;
    u8 unknown_1F4[0x78];
    float field_26C;
};
static_assert(sizeof(PlaneClass) == 0x270);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x46F];
    Ref<Object_12> field_538;
    u8 unknown_53C[0x8B8];
    Ref<Object_10> field_DF4;
};
static_assert(sizeof(EntityPose) == 0xDF8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    float field_2C0;
    u8 unknown_2C4[0x4];
    float field_2C8;
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(Object_11) == 0x2DC);
struct Object_12 {
    u8 unknown_0[0xA0];
    float field_A0;
};
static_assert(sizeof(Object_12) == 0xA4);
struct AirOpsHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsHolder) == 0x4);
#pragma pack(pop)
}
