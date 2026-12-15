// xshipsc36730e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc36730e {
#pragma pack(push, 1)
struct Object_1;
struct DYN;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct Object_1 {
    s32 items_0[1];
    u32 field_4;
    u8 unknown_8[0x4];
    u32 items_C[1];
};
static_assert(sizeof(Object_1) == 0x10);
struct DYN {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(DYN) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x28];
    u32 field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x28];
    u32 field_30;
};
static_assert(sizeof(Object_6) == 0x34);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    u32 field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
#pragma pack(pop)
}
