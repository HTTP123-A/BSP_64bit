// xscriptb68d70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb68d70e {
#pragma pack(push, 1)
struct LuaObject;
struct LuaStateOwner;
struct Object_4;

struct LuaObject {
    Ref<LuaStateOwner> words;
    s32 kind;
    s32 index;
    u8 unknown_C[0x8];
    Ref<LuaStateOwner> owned;
    s32 accuracy50percentRange;
    s32 accuracy60percentRange;
};
static_assert(sizeof(LuaObject) == 0x20);
struct LuaStateOwner {
    u8 unknown_0[0x4];
    s32 state;
};
static_assert(sizeof(LuaStateOwner) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
#pragma pack(pop)
}
