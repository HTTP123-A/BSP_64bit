// xscript6aff20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6aff20e {
#pragma pack(push, 1)
struct Object_2;
struct MissionLuaFunctionNames;
struct Object_3;
struct LuaStateHolder;
struct Object_5;
struct Object_6;
struct Object_7;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct MissionLuaFunctionNames {
    s32 field_0;
    Object_2 field_4;
};
static_assert(sizeof(MissionLuaFunctionNames) == 0x10);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_3) == 0x1C);
struct LuaStateHolder {
    s32 vtable;
    Ref<Object_5> code;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(LuaStateHolder) == 0xC);
struct Object_5 {
    u8 unknown_0[0x10];
    Ref<Object_6> field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x70];
    Ref<Object_7> field_70;
};
static_assert(sizeof(Object_6) == 0x74);
struct Object_7 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    Ref<s32> field_14;
    u8 unknown_18[0x8];
    s32 field_20;
    u8 unknown_24[0x4];
    Ref<s32> field_28;
    u8 unknown_2C[0x8];
    u16 field_34;
    u8 unknown_36[0x3E];
    s32 field_74;
};
static_assert(sizeof(Object_7) == 0x78);
#pragma pack(pop)
}
