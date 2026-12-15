// xaia216a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia216a0e {
#pragma pack(push, 1)
struct Out_of_range_std;
struct Object_2;
struct Object_3;
struct CharacterString;
struct Logic_error_std;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_28;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;

struct Out_of_range_std {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Out_of_range_std) == 0xC);
struct Object_2 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_3) == 0x20);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_6 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    Ref<Object_10> field_8;
    u8 unknown_C[0x8];
    Ref<Object_11> field_14;
    s32 field_18;
    u8 unknown_1C[0x1];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_10) == 0x20);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u32 field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
    Ref<Object_15> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_16 {
    Ref<Object_13> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u32 field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_18) == 0x30);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    u32 field_C;
    u32 field_10;
    u8 unknown_14[0x1D];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_19) == 0x34);
struct Object_20 {
    Ref<Object_17> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x28];
    u32 field_34;
};
static_assert(sizeof(Object_21) == 0x38);
struct Object_22 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_12 field_20;
};
static_assert(sizeof(Object_22) == 0x34);
struct Object_23 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_12 field_20;
};
static_assert(sizeof(Object_23) == 0x34);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    Object_12 field_14;
};
static_assert(sizeof(Object_26) == 0x28);
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    Object_12 field_14;
};
static_assert(sizeof(Object_27) == 0x28);
struct Object_29 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_12 field_20;
};
static_assert(sizeof(Object_29) == 0x34);
struct Object_28 {
    u8 items_0[1];
};
static_assert(sizeof(Object_28) == 0x1);
struct Object_30 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_12 field_20;
};
static_assert(sizeof(Object_30) == 0x34);
struct Object_31 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_12 field_20;
};
static_assert(sizeof(Object_31) == 0x34);
struct Object_32 {
    s32 field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_32) == 0x38);
struct Object_33 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u8 unknown_20[0x10];
    float field_30;
};
static_assert(sizeof(Object_33) == 0x34);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    Object_12 field_14;
    u8 unknown_28[0xC];
    u32 field_34;
};
static_assert(sizeof(Object_34) == 0x38);
#pragma pack(pop)
}
