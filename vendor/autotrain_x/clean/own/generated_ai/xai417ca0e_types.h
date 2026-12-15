// xai417ca0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai417ca0e {
#pragma pack(push, 1)
struct Object_2;
struct AvoidZoneManager;
struct Object_3;
struct Object_4;
struct Object_5;
struct AvoidZoneGroup;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Vector2f;
struct Object_12;
struct Object_13;
struct Segment2f;
struct Object_15;
struct Object_16;
struct Object_17;
struct AvoidZoneSegmentList;
struct AvoidZone;
struct Object_20;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;

struct Object_2 {
    Ref<Object_4> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct AvoidZoneManager {
    u8 unknown_0[0x8];
    Object_2 groupSlots;
    u8 unknown_10[0x48];
    s32 groupCount;
};
static_assert(sizeof(AvoidZoneManager) == 0x5C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_5 {
    s32 field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct AvoidZoneGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneGroup) == 0x4);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_7> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_7> field_0;
    Ref<Ref<Object_7>> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Segment2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Segment2f) == 0x8);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct AvoidZoneSegmentList {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(AvoidZoneSegmentList) == 0x8);
struct AvoidZone {
    Ref<Object_24> corners;
    u32 count;
    u32 lo;
    u8 unknown_C[0x8];
    float low;
    float field_18;
    float high;
    float field_20;
};
static_assert(sizeof(AvoidZone) == 0x24);
struct Object_20 {
    Ref<Object_22> field_0;
    u32 field_4;
    u32 field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
    Ref<Object_20> field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_20) == 0x40);
struct Object_21 {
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
static_assert(sizeof(Object_21) == 0x30);
struct Object_23 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_22 {
    Object_23 items_0[1];
    u32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_24 {
    Ref<Object_25> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_25) == 0x24);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
#pragma pack(pop)
}
