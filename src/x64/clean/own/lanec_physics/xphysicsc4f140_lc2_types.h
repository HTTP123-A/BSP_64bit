// xphysicsc4f140_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysicsc4f140_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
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

struct Object_1 {
    Ref<Object_7> field_0;
    s32 field_4;
    Ref<Object_5> items_8[1];
    u8 unknown_C[0xEA5C];
    Ref<Object_4> field_EA68;
    u8 unknown_EA6C[0x10];
    Ref<Object_14> field_EA7C;
    s32 field_EA80;
    s32 field_EA84;
    Ref<s32> field_EA88;
    s32 field_EA8C;
    s32 field_EA90;
    s32 field_EA94;
    Ref<Object_15> field_EA98;
    s32 field_EA9C;
    s32 field_EAA0;
    Ref<s32> field_EAA4;
    s32 field_EAA8;
    s32 field_EAAC;
    Ref<float> field_EAB0;
    s32 field_EAB4;
    s32 field_EAB8;
    s32 field_EABC;
    u8 unknown_EAC0[0x4];
    s32 field_EAC4;
};
static_assert(sizeof(Object_1) == 0xEAC8);
struct Object_2 {
    float field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    float field_10;
    float field_14;
    Ref<Object_9> field_18;
    Ref<Object_6> field_1C;
    s32 field_20;
    float field_24;
    float field_28;
    float field_2C;
    Ref<Object_12> field_30;
};
static_assert(sizeof(Object_2) == 0x34);
struct Object_3 {
    u32 items_0[87];
};
static_assert(sizeof(Object_3) == 0x15C);
struct Object_4 {
    Ref<Ref<Object_10>> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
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
    float field_30;
    float field_34;
    u8 unknown_38[0x18];
    u8 field_50;
    u8 unknown_51[0x7];
    u32 field_58;
    s32 field_5C;
};
static_assert(sizeof(Object_5) == 0x60);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct Object_7 {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    u8 unknown_24[0x4];
    float field_28;
    u32 field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    float field_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x8];
    Object_6 field_14;
};
static_assert(sizeof(Object_9) == 0x30);
struct Object_10 {
    float field_0;
    float field_4;
    Object_9 field_8;
    u8 unknown_38[0x90];
    s32 field_C8;
    Ref<Object_5> field_CC;
    Ref<Object_5> field_D0;
};
static_assert(sizeof(Object_10) == 0xD4);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x38];
    float field_50;
    u8 unknown_54[0xC];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
};
static_assert(sizeof(Object_11) == 0x84);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    float field_0;
    float field_4;
    u8 unknown_8[0x28];
    u32 field_30;
};
static_assert(sizeof(Object_13) == 0x34);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    u8 unknown_20[0x10];
    u32 field_30;
};
static_assert(sizeof(Object_16) == 0x34);
struct Object_17 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x1C];
    u32 field_30;
};
static_assert(sizeof(Object_17) == 0x34);
#pragma pack(pop)
}
