// xscript95ca70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript95ca70e {
#pragma pack(push, 1)
struct LuaObject;
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_8;
struct Bad_alloc_std;
struct Object_10;
struct LuaMachine;

struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_1 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    LuaObject field_14;
    u8 unknown_18[0x10];
    LuaObject field_28;
    u8 unknown_2C[0x10];
    LuaObject field_3C;
    u8 unknown_40[0x10];
    LuaObject field_50;
};
static_assert(sizeof(Object_1) == 0x54);
struct Object_3 {
    u8 unknown_0[0x1A08];
    Ref<Object_4> field_1A08;
};
static_assert(sizeof(Object_3) == 0x1A0C);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Object_8 {
    u8 unknown_0[0x8];
    String field_8;
    u8 unknown_10[0x4];
    u8 field_14;
    u8 unknown_15[0x3];
    Ref<Object_5> field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
