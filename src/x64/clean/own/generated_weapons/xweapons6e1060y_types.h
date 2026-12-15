// xweapons6e1060y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e1060y {
#pragma pack(push, 1)
struct DepthChargeProjectile;
struct Matrix;
struct Effect;
struct Object_3;
struct Object_5;
struct EntityPose;
struct BombProjectile;
struct Object_8;
struct Object_10;
struct Object_9;
struct Projectile;
struct Object_12;

struct DepthChargeProjectile {
    u8 unknown_0[0x2C];
    float field_2C;
    u8 unknown_30[0x44];
    u8 field_74;
    u8 unknown_75[0x3];
    float field_78;
    u8 unknown_7C[0x4];
    Ref<Object_8> field_80;
};
static_assert(sizeof(DepthChargeProjectile) == 0x84);
struct Matrix {
    u8 unknown_0[0xC];
    float w0;
    u8 unknown_10[0xC];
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
struct Effect {
    s32 vtable;
};
static_assert(sizeof(Effect) == 0x4);
struct Object_3 {
    u8 unknown_0[0x54];
    float field_54;
    u8 unknown_58[0x4];
    float field_5C;
    u8 unknown_60[0x74];
    Effect field_D4;
    u8 unknown_D8[0x1F0C];
    s32 field_1FE4;
};
static_assert(sizeof(Object_3) == 0x1FE8);
struct Object_5 {
    u8 unknown_0[0x194];
    s32 field_194;
    s32 field_198;
    s32 field_19C;
    s32 field_1A0;
};
static_assert(sizeof(Object_5) == 0x1A4);
struct EntityPose {
    u32 table;
    u8 unknown_4[0x58];
    u8 field_5C;
    u8 unknown_5D[0x6B];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct BombProjectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BombProjectile) == 0x4);
struct Object_8 {
    u8 unknown_0[0xC];
    Ref<Object_12> field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_10 {
    u8 field_0;
    float field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_9 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 items_3[5];
    float field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Projectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Projectile) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
