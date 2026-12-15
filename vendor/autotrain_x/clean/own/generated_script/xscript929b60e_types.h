// xscript929b60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript929b60e {
#pragma pack(push, 1)
struct NavPoint;
struct Object_2;
struct Object_3;
struct Object_4;
struct LuaBinding;
struct LuaObject;
struct Object_7;
struct LuaSpawn;

struct NavPoint {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NavPoint) == 0x4);
struct Object_2 {
    u8 unknown_0[0x84];
    float field_84;
};
static_assert(sizeof(Object_2) == 0x88);
struct Object_3 {
    u8 unknown_0[0x18];
    Ref<Object_4> field_18;
    s32 field_1C;
    u8 unknown_20[0x14];
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_3) == 0x3C);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct LuaBinding {
    u8 unknown_0[0x14];
    u32 emissions;
};
static_assert(sizeof(LuaBinding) == 0x18);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_7 {
    s32 field_0;
    String field_4;
    float field_C;
    LuaObject field_10;
    u8 unknown_14[0x10];
    LuaObject field_24;
};
static_assert(sizeof(Object_7) == 0x28);
struct LuaSpawn {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(LuaSpawn) == 0xC);
#pragma pack(pop)
}
