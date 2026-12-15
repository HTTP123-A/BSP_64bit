// xsharedb94b20_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsharedb94b20_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_11;
struct Object_10;
struct Object_9;
struct Object_8;
struct Object_7;
struct Object_6;
struct Object_5;
struct Object_14;
struct Object_13;
struct Object_12;

struct Object_1 {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0x4];
    u32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    Ref<u16> field_38;
    u8 unknown_3C[0x28];
    u32 field_64;
    u32 field_68;
    Ref<Object_2> field_6C;
    Ref<Object_2> field_70;
    u32 field_74;
    u8 unknown_78[0xC];
    u32 field_84;
    Ref<Object_2> field_88;
};
static_assert(sizeof(Object_1) == 0x8C);
struct Object_2 {
    u8 items_0[1];
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_4 {
    u8 unknown_0[0x1];
    u8 field_1;
};
static_assert(sizeof(Object_4) == 0x2);
struct Object_3 {
    u8 field_0;
    u8 field_1;
    Object_4 field_2;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_11 {
    u8 field_0;
};
static_assert(sizeof(Object_11) == 0x1);
struct Object_10 {
    u8 field_0;
    Object_11 field_1;
};
static_assert(sizeof(Object_10) == 0x2);
struct Object_9 {
    u8 field_0;
    Object_10 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 field_0;
    u8 items_1[3];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_7 {
    u8 field_0;
    Object_8 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_6 {
    u8 field_0;
    u8 items_1[5];
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 field_0;
    u8 items_1[6];
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_14 {
    u8 field_0;
    u8 items_1[7];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    u8 field_0;
    Object_14 field_1;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_12 {
    u8 field_0;
    u8 items_1[9];
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_12) == 0xC);
#pragma pack(pop)
}
