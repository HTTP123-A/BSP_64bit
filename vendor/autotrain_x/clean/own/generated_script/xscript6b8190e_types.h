// xscript6b8190e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b8190e {
#pragma pack(push, 1)
struct LuaInstance;
struct Object_2;
struct LuaTable;
struct LuaMachine;
struct Object_5;
struct Object_6;
struct LuaStack;

struct LuaInstance {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(LuaInstance) == 0x8);
struct Object_2 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct LuaTable {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LuaTable) == 0x8);
struct LuaMachine {
    u8 unknown_0[0x4];
    Ref<Object_6> state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct LuaStack {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LuaStack) == 0x8);
#pragma pack(pop)
}
