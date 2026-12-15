// xshipsc32d20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshipsc32d20e {
#pragma pack(push, 1)
struct DYN;
struct Object_2;
struct Object_3;
struct Object_4;

struct DYN {
    Ref<Object_2> field_0;
};
static_assert(sizeof(DYN) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x58];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(Object_3) == 0x64);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
#pragma pack(pop)
}
