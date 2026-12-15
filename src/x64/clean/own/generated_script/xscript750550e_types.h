// xscript750550e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript750550e {
#pragma pack(push, 1)
struct LineOfSightTrigger;
struct ProximityTrigger;
struct Object_3;
struct LuaTrigger;
struct Matrix;
struct VehicleClass;
struct LuaObject;
struct GameplaySettings;
struct Object_10;
struct Unit;

struct LineOfSightTrigger {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LineOfSightTrigger) == 0x4);
struct ProximityTrigger {
    u16 kind;
    u16 field_2;
    s32 rangeSq48;
    s32 timer4c;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(ProximityTrigger) == 0x18);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(Object_3) == 0x34);
struct LuaTrigger {
    u8 unknown_0[0x1C];
    String field_1C;
    u8 unknown_24[0x4];
    String field_28;
};
static_assert(sizeof(LuaTrigger) == 0x30);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x2AC];
    float field_820;
    float field_824;
    s32 field_828;
    u8 field_82C;
    u8 unknown_82D[0x3];
    Matrix field_830;
    u8 unknown_834[0x2C];
    float field_860;
    float field_864;
    float field_868;
};
static_assert(sizeof(VehicleClass) == 0x86C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Unit {
    u8 unknown_0[0x18];
    u16 paletteRetains;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Unit) == 0x1C);
#pragma pack(pop)
}
