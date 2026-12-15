// xscript6f7670e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6f7670e {
#pragma pack(push, 1)
struct LuaMW;
struct LuaObject;
struct LuaStateOwner;

struct LuaMW {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x4];
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0x4];
    float field_40;
    u8 field_44;
    u8 unknown_45[0x3];
    float field_48;
    float field_4C;
};
static_assert(sizeof(LuaMW) == 0x50);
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
