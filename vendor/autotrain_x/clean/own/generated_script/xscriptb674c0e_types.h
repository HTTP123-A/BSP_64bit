// xscriptb674c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscriptb674c0e {
#pragma pack(push, 1)
struct LuaObject;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_7;
struct LuaFundamentals;
struct Object_9;
struct Object_10;
struct LuaType;
struct Object_12;

struct LuaObject {
    Ref<Object_4> words;
    u8 unknown_4[0x4];
    s32 index;
};
static_assert(sizeof(LuaObject) == 0xC);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    String items_0[1];
};
static_assert(sizeof(Object_7) == 0x8);
struct LuaFundamentals {
    s32 vtable00;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(LuaFundamentals) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    String field_4;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct LuaType {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaType) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
#pragma pack(pop)
}
