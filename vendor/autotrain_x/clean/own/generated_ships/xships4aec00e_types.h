// xships4aec00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4aec00e {
#pragma pack(push, 1)
struct ShipPartClass;
struct LuaObject;
struct Object_3;
struct Object_6;
struct SoldierRegistry;
struct Object_7;
struct Object_9;
struct SoldierClass;
struct Object_10;
struct SingletonLifetime;
struct Object_12;

struct ShipPartClass {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ShipPartClass) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct SoldierRegistry {
    s32 field_0;
    Object_6 field_4;
};
static_assert(sizeof(SoldierRegistry) == 0x10);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_7) == 0x1C);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct SoldierClass {
    s32 field_0;
    u8 unknown_4[0x24];
    Object_9 field_28;
};
static_assert(sizeof(SoldierClass) == 0x34);
struct Object_10 {
    Ref<Object_10> field_0;
    Ref<Object_10> field_4;
    Ref<Object_10> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_10) == 0x1C);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_12> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_12 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
#pragma pack(pop)
}
