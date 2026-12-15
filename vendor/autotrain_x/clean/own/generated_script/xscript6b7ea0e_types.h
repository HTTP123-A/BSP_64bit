// xscript6b7ea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b7ea0e {
#pragma pack(push, 1)
struct LuaMachine;
struct LuaStack;
struct BSP;

struct LuaMachine {
    u8 unknown_0[0x4];
    s32 state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct LuaStack {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LuaStack) == 0x8);
struct BSP {
    u8 unknown_0[0x4];
    s32 order;
};
static_assert(sizeof(BSP) == 0x8);
#pragma pack(pop)
}
