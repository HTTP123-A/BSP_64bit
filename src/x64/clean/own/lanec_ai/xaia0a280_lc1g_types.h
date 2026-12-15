// xaia0a280_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia0a280_lc1g {
#pragma pack(push, 1)
struct AiDebug;
struct LuaObject;
struct Object_5;
struct Object_6;
struct Object_3;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_9;
struct VehicleClassRegistry;
struct Object_11;
struct VehicleClass;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Gun;
struct Object_21;
struct Object_22;
struct Ai;
struct DeviceClass;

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
    s32 words;
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_3 {
    Ref<VehicleClass> vehicleClass_0;
    Ref<VehicleClass> field_4;
    Ref<Object_14> field_8;
    Ref<AiDebug> aiDebug_C;
    LuaObject field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    u32 field_28;
    Ref<Ref<VehicleClass>> field_2C;
    Ref<Object_17> field_30;
    s32 field_34;
    s32 field_38;
    u32 field_3C;
    Ref<Object_17> field_40;
    Ref<Object_17> field_44;
    s32 field_48;
    String field_4C;
    String field_54;
    String field_5C;
    String field_64;
    String field_6C;
    LuaObject field_74;
    Object_5 field_78;
    u8 unknown_80[0xC];
    Ref<Object_15> field_8C;
    s32 field_90;
    LuaObject field_94;
    u8 unknown_98[0x10];
    u8 items_A8[5];
    u8 unknown_AD[0x23];
    u8 field_D0;
    u8 unknown_D1[0x9];
    u8 field_DA;
    u8 unknown_DB[0x1];
};
static_assert(sizeof(Object_3) == 0xDC);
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
struct Object_10 {
    float field_0;
    u8 unknown_4[0xC];
    float field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_9 {
    u8 unknown_0[0x34];
    Ref<Object_16> field_34;
    u8 unknown_38[0x14];
    s32 field_4C;
    Object_10 field_50;
};
static_assert(sizeof(Object_9) == 0x64);
struct VehicleClassRegistry {
    Ref<Object_17> slots;
};
static_assert(sizeof(VehicleClassRegistry) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    VehicleClassRegistry field_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 items_10[1];
};
static_assert(sizeof(Object_11) == 0x14);
struct VehicleClass {
    u8 vtable;
    u8 unknown_1[0x3];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_15 {
    float field_0;
    u32 field_4;
    u8 unknown_8[0xC];
    float field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_14 {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x18];
    Object_15 field_50;
};
static_assert(sizeof(Object_14) == 0x68);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    Ref<VehicleClass> vehicleClass_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x8];
    Ref<Object_22> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Gun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Gun) == 0x4);
struct Object_21 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Ai {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Ai) == 0x4);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
#pragma pack(pop)
}
