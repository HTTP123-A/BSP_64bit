// xscriptb6d1b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb6d1b0e {
#pragma pack(push, 1)
struct LuaScriptCache;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct LuaGlobals;
struct LuaStateOwner;
struct VfsManager;

struct LuaScriptCache {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LuaScriptCache) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_4) == 0x1C);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaGlobals {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaGlobals) == 0x4);
struct LuaStateOwner {
    s32 ownsState;
    u8 unknown_4[0x10];
    String places;
    u8 unknown_1C[0x8];
    String field_24;
    u8 unknown_2C[0x4D4];
    String field_500;
    u8 unknown_508[0xC];
    s32 field_514;
    s32 field_518;
    s32 field_51C;
    u8 unknown_520[0x8];
    String field_528;
};
static_assert(sizeof(LuaStateOwner) == 0x530);
struct VfsManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VfsManager) == 0x4);
#pragma pack(pop)
}
