// xships4039d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4039d0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_2;
struct Object_5;
struct Object_4;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct Object_1 {
    Ref<Object_7> field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    Ref<Object_9> field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_1) == 0x30);
struct Object_3 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    Ref<Object_4> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_8> field_C;
    u32 field_10;
    u32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 items_30[6];
    u8 unknown_36[0x2];
};
static_assert(sizeof(Object_2) == 0x38);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_4 {
    Object_5 items_0[1];
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
