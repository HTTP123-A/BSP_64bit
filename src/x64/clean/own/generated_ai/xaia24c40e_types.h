// xaia24c40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia24c40e {
#pragma pack(push, 1)
struct Object_1;
struct Object_4;
struct Object_3;
struct Object_2;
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
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;

struct Object_1 {
    u8 unknown_0[0x38];
    float field_38;
    float field_3C;
    u8 unknown_40[0x28];
    u32 field_68;
    float field_6C;
    float field_70;
    u8 unknown_74[0x28];
    u32 field_9C;
    float field_A0;
    float field_A4;
    u8 unknown_A8[0x28];
    u32 field_D0;
};
static_assert(sizeof(Object_1) == 0xD4);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    s32 field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_3) == 0x38);
struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_5 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_5) == 0x38);
struct Object_6 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_8 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_8) == 0x38);
struct Object_9 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_9) == 0x38);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_10) == 0x38);
struct Object_11 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_12) == 0x20);
struct Object_13 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_15 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_15) == 0x38);
struct Object_16 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_16) == 0x38);
struct Object_17 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_17) == 0x38);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    Object_4 field_14;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_19 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Object_4 field_20;
};
static_assert(sizeof(Object_19) == 0x38);
struct Object_20 {
    u8 unknown_0[0x14];
    Object_4 field_14;
    u8 unknown_2C[0x8];
    u32 field_34;
};
static_assert(sizeof(Object_20) == 0x38);
struct Object_21 {
    Ref<Object_1> field_0;
    Ref<Object_1> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    float field_0;
    u8 unknown_4[0x2C];
    float field_30;
    float field_34;
};
static_assert(sizeof(Object_22) == 0x38);
#pragma pack(pop)
}
