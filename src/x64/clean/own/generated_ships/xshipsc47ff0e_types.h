// xshipsc47ff0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc47ff0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    u32 field_2C;
};
static_assert(sizeof(Object_1) == 0x30);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x28];
    s32 field_30;
};
static_assert(sizeof(Object_2) == 0x34);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    s32 field_2C;
};
static_assert(sizeof(Object_3) == 0x30);
#pragma pack(pop)
}
