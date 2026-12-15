// xscript886b50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript886b50e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct LuaVariantVector;
struct MissionLua;
struct LuaMachine;
struct Object_7;
struct Object_9;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x25];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_3) == 0x34);
struct LuaVariantVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct MissionLua {
    s32 vptr;
    Ref<LuaMachine> tag;
    LuaVariantVector numVal;
    s32 cleanup;
    s32 profile;
};
static_assert(sizeof(MissionLua) == 0x14);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    String field_C;
};
static_assert(sizeof(Object_9) == 0x14);
#pragma pack(pop)
}
