// xscript9442a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9442a0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0xC];
    Ref<Object_3> field_C;
    u32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
#pragma pack(pop)
}
