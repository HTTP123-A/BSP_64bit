// xcamera_and_input6a5640y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input6a5640y {
#pragma pack(push, 1)
struct Object_2;
struct InputSettings;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct BSP;
struct Object_9;
struct Object_11;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct InputSettings {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
    Object_2 field_8;
};
static_assert(sizeof(InputSettings) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    Ref<void> field_0;
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_2> field_0;
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct BSP {
    Ref<Object_11> model;
    Ref<Object_16> order;
    u8 unknown_8[0x4];
    Ref<Object_14> particles;
    u8 unknown_10[0x4];
    Ref<Object_16> count;
};
static_assert(sizeof(BSP) == 0x18);
struct Object_9 {
    Ref<Object_12> field_0;
    Ref<u32> field_4;
    u32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    u32 field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0xC];
    u32 field_20;
    Ref<Object_14> field_24;
    u8 unknown_28[0x10];
    Object_11 field_38;
    u8 unknown_40[0x40];
    u32 field_80;
};
static_assert(sizeof(Object_10) == 0x84);
struct Object_12 {
    u8 unknown_0[0x8];
    Ref<u32> field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct Object_14 {
    Ref<Object_14> field_0;
    u8 unknown_4[0x8];
    Object_15 field_C;
};
static_assert(sizeof(Object_14) == 0x1C);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<Object_11> field_C;
    Object_6 field_10;
    Ref<Object_2> field_18;
    Ref<Object_10> field_1C;
    BSP field_20;
    u32 field_38;
    u8 unknown_3C[0x10];
    u8 field_4C;
    u8 unknown_4D[0x3];
};
static_assert(sizeof(Object_20) == 0x50);
struct Object_21 {
    Ref<Object_17> field_0;
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
#pragma pack(pop)
}
