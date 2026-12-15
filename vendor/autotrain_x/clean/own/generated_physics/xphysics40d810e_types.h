// xphysics40d810e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics40d810e {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct DYN;
struct ConvexObject;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Unknown;
struct Object_15;
struct StructuredNodeHandle;
struct Object_17;

struct Bad_alloc_std {
    s32 field_0;
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_2 {
    Ref<s32> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x8];
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct ConvexObject {
    s32 flags;
    u8 unknown_4[0x8];
    DYN field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(ConvexObject) == 0x2C);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<s32> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u16 field_6;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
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
    u8 unknown_28[0x8];
    u32 field_30;
};
static_assert(sizeof(Object_12) == 0x34);
struct Object_13 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Unknown {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unknown) == 0x4);
struct Object_15 {
    u8 unknown_0[0x14];
    Ref<u16> field_14;
    Ref<u16> field_18;
    u16 field_1C;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_15) == 0x20);
struct StructuredNodeHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredNodeHandle) == 0x4);
struct Object_17 {
    u8 unknown_0[0x18];
    Ref<u16> field_18;
    u16 field_1C;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_17) == 0x20);
#pragma pack(pop)
}
