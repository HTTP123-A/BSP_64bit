// xscript6fd8b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6fd8b0e {
#pragma pack(push, 1)
struct Ship;
struct PointEffect;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct VehicleClass;
struct GameplaySettings;
struct Object_9;
struct LuaTable;
struct LuaObject;
struct DummyKamikazePlaneClass;

struct Ship {
    u8 unknown_0[0x70];
    u32 cause;
    u8 unknown_74[0x54];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    u32 axisX;
    u8 unknown_D0[0x30];
    float field_100;
    u8 unknown_104[0x210];
    Ref<Object_4> field_314;
    u8 unknown_318[0x158];
    float field_470;
};
static_assert(sizeof(Ship) == 0x474);
struct PointEffect {
    u32 field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x2C];
    Ref<Object_3> field_2C;
};
static_assert(sizeof(Object_4) == 0x30);
struct Object_5 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
};
static_assert(sizeof(Object_5) == 0x19F0);
struct Object_6 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_6) == 0xC);
struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
};
static_assert(sizeof(VehicleClass) == 0x574);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_9 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct LuaTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaTable) == 0x4);
struct LuaObject {
    s32 words;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
    float owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct DummyKamikazePlaneClass {
    u8 unknown_0[0xA0];
    String field_A0;
    u8 unknown_A8[0x30];
    float field_D8;
    s32 field_DC;
};
static_assert(sizeof(DummyKamikazePlaneClass) == 0xE0);
#pragma pack(pop)
}
