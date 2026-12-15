// xscript9596f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9596f0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Scene;
struct LuaObject;
struct VehicleClassPartyRows;
struct Object_10;
struct VehicleClass;
struct Object_13;
struct SizedStoragePool;

struct Object_1 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_1) == 0x18);
struct Object_3 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_4 {
    u8 items_0[20];
    u32 field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    float field_0;
    float field_4;
    String field_8;
    s32 field_10;
};
static_assert(sizeof(Object_5) == 0x14);
struct Object_6 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Scene {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Scene) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct VehicleClassPartyRows {
    Ref<Object_13> field_0;
};
static_assert(sizeof(VehicleClassPartyRows) == 0x4);
struct Object_10 {
    u8 unknown_0[0x10];
    Ref<VehicleClass> vehicleClass_10[4096];
    VehicleClassPartyRows field_4010;
    s32 field_4014;
};
static_assert(sizeof(Object_10) == 0x4018);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
#pragma pack(pop)
}
