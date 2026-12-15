// xscript6c19d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6c19d0e {
#pragma pack(push, 1)
struct VehicleClass;
struct AirOps;
struct AirField;
struct Object_4;
struct Object_5;
struct LuaObject;
struct LuaReference;
struct GameplaySettings;
struct Object_9;
struct BSP;
struct LuaMachine;

struct VehicleClass {
    u8 unknown_0[0x138];
    float field_138;
    float length;
    u8 unknown_140[0x420];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x294];
    u8 isHeavyCruiser;
    u8 unknown_809[0x3];
};
static_assert(sizeof(VehicleClass) == 0x80C);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct AirField {
    u8 unknown_0[0x72C];
    AirOps hangar;
};
static_assert(sizeof(AirField) == 0x730);
struct Object_4 {
    u8 unknown_0[0x1A08];
    Ref<Object_5> field_1A08;
};
static_assert(sizeof(Object_4) == 0x1A0C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<LuaMachine> luaMachine_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_9 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_9) == 0x30);
struct BSP {
    u8 unknown_0[0xDC];
    float field_DC;
    float field_E0;
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(BSP) == 0xE8);
struct LuaMachine {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaMachine) == 0x4);
#pragma pack(pop)
}
