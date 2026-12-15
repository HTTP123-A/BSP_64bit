// xscriptb65e20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb65e20e {
#pragma pack(push, 1)
struct LuaStateOwner;

struct LuaStateOwner {
    u8 ownsState;
    u8 unknown_1[0x3];
    s32 state;
};
static_assert(sizeof(LuaStateOwner) == 0x8);
#pragma pack(pop)
}
