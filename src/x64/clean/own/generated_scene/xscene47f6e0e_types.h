// xscene47f6e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene47f6e0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Point3PtrArray;
struct Path;
struct Object_10;
struct Object_11;
struct TrafficWeights;
struct ListNode;
struct Object_14;
struct AnimEntity;
struct Object_16;
struct Object_17;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    float field_0;
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    float field_0;
};
static_assert(sizeof(Object_7) == 0x4);
struct Point3PtrArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Point3PtrArray) == 0x4);
struct Path {
    u8 unknown_0[0x14];
    Ref<Object_11> field_14;
    u8 place;
    u8 unknown_19[0x3];
};
static_assert(sizeof(Path) == 0x1C);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_11) == 0x178);
struct TrafficWeights {
    u8 unknown_0[0x4];
    Ref<float> field_4;
};
static_assert(sizeof(TrafficWeights) == 0x8);
struct ListNode {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(ListNode) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct AnimEntity {
    u8 unknown_0[0x174];
    Ref<Object_17> field_174;
    Ref<Object_16> field_178;
};
static_assert(sizeof(AnimEntity) == 0x17C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
