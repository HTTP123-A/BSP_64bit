// xships475710e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships475710e {
#pragma pack(push, 1)
struct BuoyClass;
struct LuaObject;
struct NamedClassBase;
struct Object_6;
struct Object_5;
struct BuoyClassRegistry;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct BuoyClass {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(BuoyClass) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NamedClassBase {
    u32 table;
    String field_4;
};
static_assert(sizeof(NamedClassBase) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Object_6 field_4;
};
static_assert(sizeof(Object_5) == 0x10);
struct BuoyClassRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BuoyClassRegistry) == 0x4);
struct Object_8 {
    Ref<Object_6> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Object_9> field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x8];
    Ref<Object_10> field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
#pragma pack(pop)
}
