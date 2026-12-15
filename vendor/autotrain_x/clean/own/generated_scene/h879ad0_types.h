#pragma once
#include "../auto/auto_support.h"

namespace game::h879ad0 {
#pragma pack(push, 1)
struct PointsArray;
struct DamageableClass;
struct Object_3;
struct Matrix;
struct CharacterString;
struct Object_6;
struct Object_7;
struct Object_8;
struct GameResource;
struct Object_11;
struct PointGroup;
struct CString;
struct Object_12;
struct Object_14;
struct Object_15;

struct PointsArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PointsArray) == 0x8);
struct DamageableClass {
    u8 unknown_0[0x1C];
    s32 pointsCapacitySign;
    s32 pointsBuf;
    u8 unknown_24[0x4];
    PointsArray str3cData;
    s32 buf54;
    u8 unknown_34[0x1C];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0xC];
    u32 field_60;
    Ref<Object_6> field_64;
};
static_assert(sizeof(DamageableClass) == 0x68);
struct Object_3 {
    Ref<void> field_0;
    Ref<Object_6> field_4;
    float field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_3) == 0x20);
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
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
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
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
};
static_assert(sizeof(CharacterString) == 0x7C);
struct Object_6 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    u8 unknown_0[0x48];
    Ref<Object_8> field_48;
};
static_assert(sizeof(Object_7) == 0x4C);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Vec3 field_18;
};
static_assert(sizeof(Object_8) == 0x24);
struct GameResource {
    u8 unknown_0[0x68];
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(GameResource) == 0x70);
struct Object_11 {
    Ref<Object_11> field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct PointGroup {
    u8 unknown_0[0xC];
    Object_11 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
    u32 field_20;
    s32 field_24;
    u8 unknown_28[0x20];
    Ref<Vec3> field_48;
};
static_assert(sizeof(PointGroup) == 0x4C);
struct CString {
    Ref<CString> cString_0;
};
static_assert(sizeof(CString) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    CString field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct Object_14 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_15) == 0x18);
#pragma pack(pop)
}
