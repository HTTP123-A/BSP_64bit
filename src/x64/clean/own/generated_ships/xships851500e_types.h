// xships851500e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships851500e {
#pragma pack(push, 1)
struct StationaryClass;
struct StationaryProp;
struct LuaObject;
struct Object_4;
struct SubmarineUnit;
struct UnitController;
struct Object_8;
struct Object_9;

struct StationaryClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StationaryClass) == 0x4);
struct StationaryProp {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StationaryProp) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_4 {
    u32 table;
    float field_4;
    String field_8;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 field_1C;
    u8 unknown_1D[0xB];
    s32 field_28;
    u8 unknown_2C[0xC];
    s32 field_38;
};
static_assert(sizeof(Object_4) == 0x3C);
struct SubmarineUnit {
    u8 unknown_0[0x1018];
    Ref<Object_8> field_1018;
    u8 unknown_101C[0x1F4];
    Ref<Object_9> field_1210;
    u8 unknown_1214[0x54];
    s32 field_1268;
};
static_assert(sizeof(SubmarineUnit) == 0x126C);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
struct Object_8 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    u8 unknown_0[0x208];
    Ref<Object_9> field_208;
};
static_assert(sizeof(Object_9) == 0x20C);
#pragma pack(pop)
}
