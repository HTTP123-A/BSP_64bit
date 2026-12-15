// xeffects4087f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects4087f0e {
#pragma pack(push, 1)
struct LightningSegmentVector;
struct Object_2;
struct Object_3;
struct LightningModel;
struct Object_5;
struct Object_6;
struct Object_8;
struct LegacySboString;
struct Math;
struct Vector3f;
struct Vector2f;
struct ClockTimestamp;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;

struct LightningSegmentVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LightningSegmentVector) == 0xC);
struct Object_2 {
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
};
static_assert(sizeof(Object_2) == 0x30);
struct Object_3 {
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
};
static_assert(sizeof(Object_3) == 0x30);
struct LightningModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightningModel) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x54];
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_6) == 0x60);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_8 field_4;
    u8 unknown_5[0xF];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct ClockTimestamp {
    u32 ticks;
    s32 field_4;
    s32 frequency;
    s32 field_C;
};
static_assert(sizeof(ClockTimestamp) == 0x10);
struct Object_13 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
#pragma pack(pop)
}
