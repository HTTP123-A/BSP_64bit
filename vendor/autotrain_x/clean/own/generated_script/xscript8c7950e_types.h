// xscript8c7950e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript8c7950e {
#pragma pack(push, 1)
struct LuaBinding;
struct Object_3;
struct LuaObject;
struct LuaStateOwner;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;

struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct Object_3 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_6 {
    u8 unknown_0[0x648];
    s32 field_648;
};
static_assert(sizeof(Object_6) == 0x64C);
struct Object_7 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
#pragma pack(pop)
}
