// xsounda865f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsounda865f0e {
#pragma pack(push, 1)
struct DialogTable;
struct Object_2;
struct Object_3;

struct DialogTable {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
    s32 field_C;
};
static_assert(sizeof(DialogTable) == 0x10);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
#pragma pack(pop)
}
