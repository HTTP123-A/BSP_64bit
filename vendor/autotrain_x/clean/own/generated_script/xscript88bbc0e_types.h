// xscript88bbc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript88bbc0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct LuaBinding;
struct LuaScriptOverrideList;
struct LuaStateHolder;

struct Object_1 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct LuaBinding {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaBinding) == 0x4);
struct LuaScriptOverrideList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaScriptOverrideList) == 0x4);
struct LuaStateHolder {
    u8 unknown_0[0xC];
    LuaScriptOverrideList field_C;
    u8 unknown_10[0x4];
    Object_1 field_14;
};
static_assert(sizeof(LuaStateHolder) == 0x1C);
#pragma pack(pop)
}
