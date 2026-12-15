// xscript6b85f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6b85f0e {
#pragma pack(push, 1)
struct LuaMachine;
struct LuaStack;
struct LuaStateHolder;
struct LuaVariantVector;
struct Object_5;
struct MissionLua;

struct LuaMachine {
    u8 unknown_0[0x4];
    s32 state;
};
static_assert(sizeof(LuaMachine) == 0x8);
struct LuaStack {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LuaStack) == 0x8);
struct LuaStateHolder {
    s32 vtable;
    s32 code;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(LuaStateHolder) == 0xC);
struct LuaVariantVector {
    Ref<Object_5> data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
#pragma pack(pop)
}
