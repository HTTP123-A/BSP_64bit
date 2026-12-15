// xscript6b7e70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b7e70e {
#pragma pack(push, 1)
struct LuaMachine;
struct Object_2;

struct LuaMachine {
    u8 unknown_0[0x4];
    Ref<Object_2> state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
#pragma pack(pop)
}
