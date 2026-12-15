// xscriptb65f50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb65f50e {
#pragma pack(push, 1)
struct LuaObject;

struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    u8 unknown_C[0x4];
    u8 tracked;
    u8 unknown_11[0x3];
};
static_assert(sizeof(LuaObject) == 0x14);
#pragma pack(pop)
}
