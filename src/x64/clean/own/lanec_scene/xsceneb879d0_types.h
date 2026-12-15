// xsceneb879d0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneb879d0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct AnimationChannelsItem;
struct Object_6;
struct ResourceItem;
struct Object_8;
struct ResourceInstance;
struct PointerVector;
struct Object_11;
struct Group;
struct Object_13;
struct Object_14;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct AnimationChannelsItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AnimationChannelsItem) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct ResourceItem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ResourceItem) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct ResourceInstance {
    s32 table;
};
static_assert(sizeof(ResourceInstance) == 0x4);
struct PointerVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(PointerVector) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Group {
    u8 unknown_0[0x8];
    float bounds;
    float key;
    float x;
    float constructor;
    float box;
    float nextSibling;
    float word50;
    float field_24;
    float allocationCleanup;
    float placementCleanup;
};
static_assert(sizeof(Group) == 0x30);
struct Object_13 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_14) == 0x18);
#pragma pack(pop)
}
