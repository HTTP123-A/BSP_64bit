// xweapons428bb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons428bb0e {
#pragma pack(push, 1)
struct BitCursor;
struct Object_2;
struct Object_3;

struct BitCursor {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    Ref<BitCursor> bitCursor_8;
    s32 field_C;
};
static_assert(sizeof(BitCursor) == 0x10);
struct Object_2 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 field_0;
};
static_assert(sizeof(Object_3) == 0x1);
#pragma pack(pop)
}
