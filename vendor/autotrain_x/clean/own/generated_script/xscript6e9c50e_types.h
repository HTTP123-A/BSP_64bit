// xscript6e9c50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6e9c50e {
#pragma pack(push, 1)
struct LuaObject;
struct Object_1;
struct Object_3;
struct Object_4;
struct VehicleClass;
struct GameplaySettings;
struct Object_8;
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
struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x294];
    u8 isHeavyCruiser;
    u8 field_809;
    u8 unknown_80A[0x2];
};
static_assert(sizeof(VehicleClass) == 0x80C);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_8 {
    u8 unknown_0[0x30];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_8) == 0x38);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
