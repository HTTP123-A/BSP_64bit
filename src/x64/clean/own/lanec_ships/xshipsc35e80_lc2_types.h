// xshipsc35e80_lc2_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc35e80_lc2 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_6;
struct Object_5;

struct Object_1 {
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
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_1) == 0x60);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_3 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_5 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_5) == 0xC);
#pragma pack(pop)
}
