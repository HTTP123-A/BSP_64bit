// xscriptbcf140_lc3_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptbcf140_lc3 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u16 items_0[1];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0xB34];
    u32 field_B34;
    u8 unknown_B38[0x1C];
    s32 items_B54[2];
    u8 unknown_B5C[0x8EC];
    s32 field_1448;
    s32 field_144C;
    u8 items_1450[1];
    u8 unknown_1451[0x24F];
    s32 field_16A0;
    s32 field_16A4;
};
static_assert(sizeof(Object_3) == 0x16A8);
struct Object_4 {
    Ref<Object_1> field_0;
    s32 field_4;
    Ref<Object_5> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    Ref<Object_6> field_0;
    u8 unknown_4[0x8];
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
