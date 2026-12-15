// xscript880220e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript880220e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;

struct Object_1 {
    u8 unknown_0[0x42C];
    s32 field_42C;
};
static_assert(sizeof(Object_1) == 0x430);
struct Object_2 {
    u8 unknown_0[0x19F0];
    Ref<Object_3> field_19F0;
};
static_assert(sizeof(Object_2) == 0x19F4);
struct Object_3 {
    u8 unknown_0[0xA8];
    Ref<Object_8> field_A8;
};
static_assert(sizeof(Object_3) == 0xAC);
struct Object_4 {
    s32 field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 field_0;
    u8 field_1;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
#pragma pack(pop)
}
