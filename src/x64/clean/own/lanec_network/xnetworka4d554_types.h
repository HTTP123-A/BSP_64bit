// xnetworka4d554_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka4d554 {
#pragma pack(push, 1)
struct Object_2;
struct Object_1;
struct Object_3;
struct Object_5;
struct Object_4;
struct Object_7;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;

struct Object_2 {
    u8 field_0;
};
static_assert(sizeof(Object_2) == 0x1);
struct Object_1 {
    u8 field_0;
    Object_2 field_1;
};
static_assert(sizeof(Object_1) == 0x2);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_5 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_5) == 0x2);
struct Object_4 {
    u8 field_0;
    Object_5 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_7 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_6 {
    u8 field_0;
    u8 items_1[5];
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_8 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_8) == 0x2);
struct Object_9 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_12 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_11) == 0x8);
#pragma pack(pop)
}
