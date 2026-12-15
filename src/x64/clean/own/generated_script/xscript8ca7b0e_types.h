// xscript8ca7b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8ca7b0e {
#pragma pack(push, 1)
struct Object_1;
struct Out_of_range_std;
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Out_of_range_std {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Out_of_range_std) == 0x8);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
#pragma pack(pop)
}
