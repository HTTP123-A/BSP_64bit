// xships93adf0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships93adf0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_6;

struct Object_1 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_1) == 0x14);
struct Object_2 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
#pragma pack(pop)
}
