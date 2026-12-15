// xshared4010e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared4010e0e {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct RecursiveCriticalSection;
struct Shape_Dyn;
struct AllocatorListElement;
struct Object_5;
struct Object_6;
struct Object_8;
struct LegacySboString;
struct Mit;
struct Object_10;
struct Object_12;
struct Object_11;

struct Bad_alloc_std {
    s32 field_0;
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct RecursiveCriticalSection {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(RecursiveCriticalSection) == 0x1C);
struct Shape_Dyn {
    s32 field_0;
};
static_assert(sizeof(Shape_Dyn) == 0x4);
struct AllocatorListElement {
    s32 nativeVtable00;
    Ref<Object_5> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(AllocatorListElement) == 0xC);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct LegacySboString {
    u8 unknown_0[0x4];
    Object_8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Mit {
    u8 unknown_0[0x28];
    Ref<Object_10> field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    s32 field_34;
};
static_assert(sizeof(Mit) == 0x38);
struct Object_10 {
    Ref<Object_11> items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    u32 field_0;
    u8 unknown_4[0x24];
    u32 field_28;
};
static_assert(sizeof(Object_12) == 0x2C);
struct Object_11 {
    u8 unknown_0[0x24];
    Object_12 field_24;
    u8 unknown_50[0x14B0];
    u16 field_1500;
    u8 unknown_1502[0x2];
};
static_assert(sizeof(Object_11) == 0x1504);
#pragma pack(pop)
}
