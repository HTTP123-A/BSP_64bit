// xsceneae7eb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae7eb0e {
#pragma pack(push, 1)
struct Object_1;
struct FoliageTypeRecordVector;
struct FoliageTypeGroup;
struct TerrainWeakLink;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Vector2f;
struct Object_13;
struct Object_14;
struct Object_15;
struct Transform;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<FoliageTypeRecordVector> foliageTypeRecordVector_4;
    Ref<FoliageTypeRecordVector> foliageTypeRecordVector_8;
    Ref<FoliageTypeRecordVector> foliageTypeRecordVector_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct FoliageTypeRecordVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(FoliageTypeRecordVector) == 0x8);
struct FoliageTypeGroup {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    Ref<Object_1> field_1C;
};
static_assert(sizeof(FoliageTypeGroup) == 0x20);
struct TerrainWeakLink {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_5> field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(TerrainWeakLink) == 0x20);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(Object_7) == 0x54);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_8) == 0x48);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_9) == 0x48);
struct Object_10 {
    float field_0;
    float field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 unknown_30[0x4];
    float field_34;
    float field_38;
    float field_3C;
    s32 field_40;
    s32 field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(Object_10) == 0x70);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x8];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(Object_11) == 0x34);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_13 {
    u8 unknown_0[0x30];
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_13) == 0x40);
struct Object_14 {
    Ref<Object_15> field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC7];
    float field_124;
};
static_assert(sizeof(Transform) == 0x128);
#pragma pack(pop)
}
