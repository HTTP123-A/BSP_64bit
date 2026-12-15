// xscriptb66bd0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb66bd0e {
#pragma pack(push, 1)
struct LuaStateOwner;
struct Object_2;

struct LuaStateOwner {
    u8 unknown_0[0x4];
    s32 state;
};
static_assert(sizeof(LuaStateOwner) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
#pragma pack(pop)
}
