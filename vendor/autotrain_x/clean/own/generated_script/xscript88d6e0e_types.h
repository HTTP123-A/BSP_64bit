// xscript88d6e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript88d6e0e {
#pragma pack(push, 1)
struct LuaObject;
struct LuaStateOwner;
struct LuaValue;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Matrix;

struct LuaObject {
    u8 unknown_0[0x14];
    float owned;
    float accuracy50percentRange;
    float accuracy60percentRange;
};
static_assert(sizeof(LuaObject) == 0x20);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaValue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaValue) == 0x4);
struct Object_5 {
    u8 unknown_0[0x1ED4];
    Ref<Object_6> field_1ED4;
};
static_assert(sizeof(Object_5) == 0x1ED8);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x90];
    Ref<Object_8> field_90;
};
static_assert(sizeof(Object_7) == 0x94);
struct Object_8 {
    u8 unknown_0[0x24];
    Ref<Object_9> field_24;
};
static_assert(sizeof(Object_8) == 0x28);
struct Object_9 {
    u8 unknown_0[0xA4];
    float field_A4;
};
static_assert(sizeof(Object_9) == 0xA8);
struct Matrix {
    u8 unknown_0[0x34];
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
#pragma pack(pop)
}
