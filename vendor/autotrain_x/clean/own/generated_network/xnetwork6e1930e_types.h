// xnetwork6e1930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork6e1930e {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;
struct BulletClass;
struct Object_4;
struct Object_5;
struct Matrix;
struct Projectile;
struct SimObject;
struct EntityPose;
struct Object_10;
struct Object_11;
struct Object_12;
struct Session;
struct Object_14;
struct Object_15;

struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SessionMessage {
    u32 table;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 source;
    u8 unknown_10[0x8];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    u8 direction;
    u8 unknown_1D[0x1];
    u16 field_1E;
    u16 entries;
    u8 unknown_22[0x2];
    float field_24;
    float field_28;
    float position;
    Object_2 field_30;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x5C];
    s32 field_B0;
    u8 unknown_B4[0x10];
    u8 field_C4;
    u8 unknown_C5[0x4B];
    float field_110;
    float field_114;
    float field_118;
    u8 field_11C;
    u8 unknown_11D[0x1];
    u16 field_11E;
};
static_assert(sizeof(SessionMessage) == 0x120);
struct BulletClass {
    Ref<Object_10> field_0;
    s32 field_4;
};
static_assert(sizeof(BulletClass) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
    u8 unknown_10[0x1C];
    u32 field_2C;
};
static_assert(sizeof(Object_4) == 0x30);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Projectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Projectile) == 0x4);
struct SimObject {
    u32 table;
};
static_assert(sizeof(SimObject) == 0x4);
struct EntityPose {
    u8 unknown_0[0x58];
    s32 field_58;
    u8 unknown_5C[0x18];
    Matrix local;
    u8 unknown_B0[0x18];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x240];
    Projectile field_310;
    u8 unknown_314[0x4];
    float field_318;
    float field_31C;
    float field_320;
    u8 unknown_324[0xC0];
    SimObject field_3E4;
    u8 unknown_3E8[0x28];
    float field_410;
    u8 unknown_414[0x4];
    Matrix field_418;
    u8 unknown_454[0x4];
    u8 field_458;
    u8 unknown_459[0x3];
};
static_assert(sizeof(EntityPose) == 0x45C);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Session {
    u8 mode[1];
    u8 unknown_1[0xF3];
    s32 role;
};
static_assert(sizeof(Session) == 0xF8);
struct Object_14 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_14) == 0x1FE8);
struct Object_15 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_15) == 0x178);
#pragma pack(pop)
}
