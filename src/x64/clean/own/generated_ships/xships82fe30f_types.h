// xships82fe30f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships82fe30f {
#pragma pack(push, 1)
struct Object_2;
struct Vector3f;
struct Matrix;
struct PointsArray;
struct ShipIndexedPointArray;
struct Object_7;
struct Object_8;
struct Object_9;
struct ShipClass;
struct ShipIdleRecord;
struct Object_10;
struct Object_12;
struct CharacterString;
struct PointGroup;
struct Object_15;
struct Object_16;
struct Object_17;
struct MSVC;
struct GameResource;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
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
    u32 field_40;
    u8 unknown_44[0x4];
    float field_48;
    Vector3f field_4C;
    float field_58;
    float field_5C;
    u8 unknown_60[0x4];
    u32 field_64;
    u8 unknown_68[0x8];
    u32 field_70;
    u8 unknown_74[0x8];
    u32 field_7C;
    u8 unknown_80[0x8];
    u32 field_88;
};
static_assert(sizeof(Matrix) == 0x8C);
struct PointsArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PointsArray) == 0x8);
struct ShipIndexedPointArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ShipIndexedPointArray) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct ShipClass {
    u8 unknown_0[0x4];
    s32 maxRotAngleChangeRatio;
    s32 maxSpeed;
    u8 unknown_C[0x44];
    Ref<GameResource> damageToDeath;
    u8 unknown_54[0x4C];
    float length;
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x4CC];
    float field_578;
    float field_57C;
    float field_580;
    Object_2 field_584;
    u8 unknown_590[0x4];
    float field_594;
    float field_598;
    float field_59C;
    float field_5A0;
    float field_5A4;
    float field_5A8;
    u8 unknown_5AC[0x4];
    Matrix field_5B0;
    u8 unknown_63C[0x14];
    PointsArray field_650;
    s32 field_658;
    u8 unknown_65C[0x1C];
    ShipIndexedPointArray field_678;
    s32 field_680;
    PointsArray field_684;
    s32 field_68C;
    u8 unknown_690[0x3C];
    Object_7 field_6CC;
    u8 unknown_6D8[0x4];
    Object_8 field_6DC;
    s32 field_6E4;
    u8 unknown_6E8[0x4];
    Object_9 field_6EC;
    u8 unknown_6F8[0x8];
    s32 field_700;
    u8 unknown_704[0x18];
    float field_71C;
};
static_assert(sizeof(ShipClass) == 0x720);
struct ShipIdleRecord {
    s32 field_0;
};
static_assert(sizeof(ShipIdleRecord) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    ShipIdleRecord field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_10) == 0x40);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(CharacterString) == 0x28);
struct PointGroup {
    u8 unknown_0[0x48];
    Ref<Object_16> field_48;
    s32 field_4C;
};
static_assert(sizeof(PointGroup) == 0x50);
struct Object_15 {
    u8 items_0[12];
    Vec3 field_C;
    Vec3 field_18;
    Vec3 field_24;
    Vec3 field_30;
    Vec3 field_3C;
    Vec3 field_48;
    Vec3 field_54;
    Vec3 field_60;
    Vec3 field_6C;
    Vec3 field_78;
    Vec3 field_84;
};
static_assert(sizeof(Object_15) == 0x90);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Vec3 field_18;
};
static_assert(sizeof(Object_16) == 0x24);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
#pragma pack(pop)
}
