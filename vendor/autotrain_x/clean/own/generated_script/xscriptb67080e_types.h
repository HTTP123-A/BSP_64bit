// xscriptb67080e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb67080e {
#pragma pack(push, 1)
struct LuaObject;
struct Object_2;
struct LuaStateOwner;

struct LuaObject {
    Ref<LuaStateOwner> words;
    u8 unknown_4[0x4];
    s32 index;
};
static_assert(sizeof(LuaObject) == 0xC);
struct Object_2 {
    Ref<LuaStateOwner> luaStateOwner_0;
    s32 field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_2) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
    s32 state;
    u8 unknown_8[0x4];
    s32 placeShift;
};
static_assert(sizeof(LuaStateOwner) == 0x10);
#pragma pack(pop)
}
