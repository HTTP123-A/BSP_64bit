// xai9fd570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9fd570e {
#pragma pack(push, 1)
struct LandStateObserverVector;
struct Bot;
struct EntityPose;
struct PointObserverElement;
struct Object_5;
struct GGame;
struct Object_7;
struct Object_8;
struct Matrix;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Bad_alloc_std;
struct Exception_std;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;

struct LandStateObserverVector {
    Ref<Object_8> field_0;
};
static_assert(sizeof(LandStateObserverVector) == 0x4);
struct Bot {
    u8 unknown_0[0x8];
    s32 field_8;
    LandStateObserverVector field_C;
    s32 field_10;
};
static_assert(sizeof(Bot) == 0x14);
struct EntityPose {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x32C];
    float field_434;
    u8 unknown_438[0xC];
    float field_444;
    float field_448;
};
static_assert(sizeof(EntityPose) == 0x44C);
struct PointObserverElement {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    float field_1C;
    float field_20;
    u32 field_24;
};
static_assert(sizeof(PointObserverElement) == 0x28);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x58];
    Ref<Object_7> field_64;
};
static_assert(sizeof(Object_5) == 0x68);
struct GGame {
    u8 unknown_0[0x19CC];
    Ref<Object_5> field_19CC;
    u8 unknown_19D0[0x574C];
    float lowX;
    u8 unknown_7120[0x4];
    float highZ;
    float highX;
    u8 unknown_712C[0x4];
    float lowZ;
};
static_assert(sizeof(GGame) == 0x7134);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x14];
    u8 items_14[1];
    u8 unknown_15[0x3];
};
static_assert(sizeof(Object_8) == 0x18);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_9 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x4];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_9) == 0x110);
struct Object_11 {
    u8 unknown_0[0x434];
    float field_434;
    u8 unknown_438[0xC];
    float field_444;
    float field_448;
    u8 unknown_44C[0x18];
    float field_464;
    u8 unknown_468[0xC];
    float field_474;
    float field_478;
};
static_assert(sizeof(Object_11) == 0x47C);
struct Object_12 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u32 field_C;
    s32 field_10;
    u32 field_14;
    s32 field_18;
    u8 unknown_1C[0x5];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_18) == 0x24);
struct Object_19 {
    s32 field_0;
    float field_4;
    u8 unknown_8[0x18];
    u32 field_20;
};
static_assert(sizeof(Object_19) == 0x24);
struct Object_20 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_21 {
    s32 field_0;
    float field_4;
    u8 unknown_8[0x18];
    u32 field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_22 {
    u8 items_0[32];
    u32 field_20;
};
static_assert(sizeof(Object_22) == 0x24);
struct Object_23 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_23) == 0x20);
struct Object_24 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_24) == 0x20);
struct Object_25 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_25) == 0x20);
struct Object_26 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_27 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_27) == 0x24);
struct Object_28 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_28) == 0x20);
struct Object_29 {
    Ref<Object_29> field_0;
    Ref<Object_29> field_4;
    Ref<Object_29> field_8;
};
static_assert(sizeof(Object_29) == 0xC);
#pragma pack(pop)
}
