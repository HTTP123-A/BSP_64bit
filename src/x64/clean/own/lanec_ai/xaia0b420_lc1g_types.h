// xaia0b420_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia0b420_lc1g {
#pragma pack(push, 1)
struct AiDebug;
struct LuaObject;
struct Object_3;
struct Object_6;
struct Object_5;
struct Object_7;
struct Object_8;
struct VehicleClass;
struct Object_10;
struct VehicleClassRegistry;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Ai;

struct AiDebug {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x57];
    s32 field_5C;
    u8 unknown_60[0xD4];
    s32 field_134;
};
static_assert(sizeof(AiDebug) == 0x138);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_3 {
    Ref<VehicleClass> vehicleClass_0;
    Ref<VehicleClass> field_4;
    LuaObject field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_3) == 0x18);
struct Object_6 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<VehicleClass>> field_4;
    Ref<Object_10> field_8;
    s32 field_C;
    Ref<Object_13> field_10;
    s32 field_14;
    s32 field_18;
    u32 field_1C;
    Ref<Object_10> field_20;
    Ref<Object_10> field_24;
    s32 field_28;
    s32 field_2C;
    String field_30;
    s32 field_38;
    Ref<AiDebug> aiDebug_3C;
    String field_40;
    Ref<Object_14> field_48;
    s32 field_4C;
    LuaObject field_50;
    u8 unknown_54[0x10];
    LuaObject field_64;
    u8 unknown_68[0x10];
    u8 items_78[5];
    u8 unknown_7D[0x23];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(Object_5) == 0xA4);
struct Object_7 {
    u8 items_0[1];
    u8 items_1[1];
};
static_assert(sizeof(Object_7) == 0x2);
struct Object_8 {
    u8 field_0;
    u8 unknown_1[0x33];
    s32 field_34;
};
static_assert(sizeof(Object_8) == 0x38);
struct VehicleClass {
    u8 vtable;
    u8 unknown_1[0x3];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_10 {
    Ref<VehicleClass> vehicleClass_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct VehicleClassRegistry {
    Ref<Object_10> slots;
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    VehicleClassRegistry field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 items_10[1];
};
static_assert(sizeof(Object_12) == 0x14);
struct Object_14 {
    u8 unknown_0[0x50];
    float field_50;
    u8 unknown_54[0x10];
    float field_64;
};
static_assert(sizeof(Object_14) == 0x68);
struct Object_13 {
    u8 items_0[1];
};
static_assert(sizeof(Object_13) == 0x1);
struct Object_15 {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x14];
    s32 field_4C;
    float field_50;
    u8 unknown_54[0x10];
    float field_64;
};
static_assert(sizeof(Object_15) == 0x68);
struct Ai {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Ai) == 0x4);
#pragma pack(pop)
}
