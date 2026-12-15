// xweapons547250e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons547250e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct RefCountedPointerArray;

struct Object_1 {
    u8 unknown_0[0x5B0];
    u32 field_5B0;
    s32 field_5B4;
};
static_assert(sizeof(Object_1) == 0x5B8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct RefCountedPointerArray {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(RefCountedPointerArray) == 0x8);
#pragma pack(pop)
}
