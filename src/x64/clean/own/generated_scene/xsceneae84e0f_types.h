// xsceneae84e0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae84e0f {
#pragma pack(push, 1)
struct Object_2;
struct FoliageSystem;
struct LuaObject;
struct LuaStateOwner;
struct FoliageTypeRecord;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct FoliageSystem {
    u8 unknown_0[0x4];
    Object_2 foliage;
};
static_assert(sizeof(FoliageSystem) == 0x10);
struct LuaObject {
    u8 words[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(LuaObject) == 0x8);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct FoliageTypeRecord {
    u8 unknown_0[0x60];
    LuaStateOwner field_60;
};
static_assert(sizeof(FoliageTypeRecord) == 0x64);
#pragma pack(pop)
}
