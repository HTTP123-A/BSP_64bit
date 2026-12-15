// xai416270e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai416270e {
#pragma pack(push, 1)
struct Object_1;
struct Geometry;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct AvoidZone;
struct Object_8;
struct Math;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct AvoidZoneSegment;
struct AvoidZoneGroup;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;

struct Object_1 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    Ref<Object_1> field_10;
    Ref<Object_1> field_14;
};
static_assert(sizeof(Object_1) == 0x18);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Geometry) == 0x10);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_5) == 0x20);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct AvoidZone {
    Ref<Object_8> corners;
    s32 count;
    u8 unknown_8[0xC];
    Geometry low;
};
static_assert(sizeof(AvoidZone) == 0x24);
struct Object_8 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Math {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Math) == 0x20);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x10];
    Ref<Object_14> field_10;
    Ref<Object_14> field_14;
    Ref<Object_14> field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(Object_14) == 0x20);
struct AvoidZoneSegment {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneSegment) == 0x4);
struct AvoidZoneGroup {
    u8 unknown_0[0x4];
    Ref<Object_17> colour;
    s32 names;
};
static_assert(sizeof(AvoidZoneGroup) == 0xC);
struct Object_17 {
    Ref<AvoidZone> avoidZone_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x3];
    u8 field_3;
    Ref<AvoidZoneGroup> avoidZoneGroup_4;
    float field_8;
};
static_assert(sizeof(Object_20) == 0xC);
#pragma pack(pop)
}
