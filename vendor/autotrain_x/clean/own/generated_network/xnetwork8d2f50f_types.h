// xnetwork8d2f50f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork8d2f50f {
#pragma pack(push, 1)
struct MultiGlobals;
struct LuaObject;
struct LuaStateOwner;
struct LuaReference;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct NetworkConsoleSend;

struct MultiGlobals {
    u8 unknown_0[0x10];
    u32 field_10;
    u8 unknown_14[0x8];
    u32 field_1C;
    u8 unknown_20[0x8];
    u32 field_28;
    u8 unknown_2C[0x8];
    u32 field_34;
    u8 unknown_38[0x8];
    s32 items_40[19];
    s32 items_8C[1];
    u8 unknown_90[0x10];
    float items_A0[1];
    u8 unknown_A4[0x14];
    s32 field_B8;
    float field_BC;
    float field_C0;
};
static_assert(sizeof(MultiGlobals) == 0xC4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_6 {
    u8 field_0;
};
static_assert(sizeof(Object_6) == 0x1);
struct Object_7 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x5C];
    Ref<Object_11> field_5C;
};
static_assert(sizeof(Object_10) == 0x60);
struct Object_11 {
    u8 unknown_0[0x24];
    u32 field_24;
    Ref<Object_12> field_28;
    Ref<Object_12> field_2C;
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    Ref<Object_13> field_C;
    u8 unknown_10[0x424];
    u32 field_434;
};
static_assert(sizeof(Object_12) == 0x438);
struct Object_13 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_14) == 0x8);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
#pragma pack(pop)
}
