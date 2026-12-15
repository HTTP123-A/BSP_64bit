// xscript6b80e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b80e0e {
#pragma pack(push, 1)
struct LuaMachine;
struct Object_2;
struct Object_3;

struct LuaMachine {
    u8 unknown_0[0x4];
    Ref<Object_2> state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct Object_2 {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
#pragma pack(pop)
}
