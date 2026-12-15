// xshareda626b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshareda626b0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_7;
struct Object_6;
struct Object_5;
struct Object_8;
struct Object_11;
struct Object_10;
struct Object_9;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_22;
struct Object_21;
struct Object_23;

struct Object_1 {
    u8 field_0;
    u8 unknown_1[0x3];
    u32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x4];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
    s32 field_8;
    Ref<Object_1> field_C;
    u8 unknown_10[0x4];
    Object_3 items_14[32];
    s32 field_114;
    u32 field_118;
    s32 field_11C;
    Ref<Object_4> field_120;
};
static_assert(sizeof(Object_2) == 0x124);
struct Object_4 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_7 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_7) == 0x2);
struct Object_6 {
    u8 field_0;
    Object_7 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_5 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_8 {
    u8 unknown_0[0x1];
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_11 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_11) == 0x2);
struct Object_10 {
    u8 field_0;
    Object_11 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_9 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_13> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    double field_0;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_17> field_0;
    u8 unknown_4[0x208];
    u32 field_20C;
};
static_assert(sizeof(Object_15) == 0x210);
struct Object_16 {
    u8 items_0[1];
    u8 items_1[1];
};
static_assert(sizeof(Object_16) == 0x2);
struct Object_17 {
    u8 field_0;
};
static_assert(sizeof(Object_17) == 0x1);
struct Object_18 {
    u8 field_0;
};
static_assert(sizeof(Object_18) == 0x1);
struct Object_19 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_20) == 0x2);
struct Object_22 {
    u8 unknown_0[0x1];
    u8 items_1[1];
};
static_assert(sizeof(Object_22) == 0x2);
struct Object_21 {
    u8 field_0;
    Object_22 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_23 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
#pragma pack(pop)
}
