// xscripta37650e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscripta37650e {
#pragma pack(push, 1)
struct LuaBinding;
struct LuaObject;
struct LuaStateOwner;
struct AiGroup;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct AiGroup {
    u8 unknown_0[0x5648];
    u8 field_5648;
    u8 unknown_5649[0x3];
};
static_assert(sizeof(AiGroup) == 0x564C);
#pragma pack(pop)
}
