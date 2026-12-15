// xships9322f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships9322f0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Bad_alloc_std;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    Ref<Object_1> field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
