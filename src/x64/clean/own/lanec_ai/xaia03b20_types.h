// xaia03b20_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia03b20 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct AiDebug;
struct Ai;
struct VehicleClass;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Bad_alloc_std;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct AiGroup;
struct AiGroupRecords;
struct DeviceClass;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_1> field_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct AiDebug {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(AiDebug) == 0x8);
struct Ai {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Ai) == 0x58);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_12) == 0x58);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<DeviceClass> deviceClass_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    Ref<Object_5> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_6> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Ref<VehicleClass>> field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    Ref<Ref<VehicleClass>> field_14;
    s32 field_18;
    s32 field_1C;
    AiDebug field_20;
    u32 field_28;
};
static_assert(sizeof(Object_22) == 0x2C);
struct Object_23 {
    Ref<VehicleClass> vehicleClass_0;
    Ref<VehicleClass> field_4;
    String field_8;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    String field_30;
    String field_38;
    String field_40;
    Ref<Object_22> field_48;
    s32 field_4C;
    Ref<char> sizedStoragePool_50;
    AiDebug field_54;
    s32 field_5C;
    Ref<char> sizedStoragePool_60;
    String field_64;
    s32 field_6C;
    Ref<char> sizedStoragePool_70;
    AiDebug field_74;
    String field_7C;
    AiDebug field_84;
    AiDebug field_8C;
    AiDebug field_94;
    s32 field_9C;
    Ref<char> sizedStoragePool_A0;
    String field_A4;
};
static_assert(sizeof(Object_23) == 0xAC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_29> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_30> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Object_27 {
    Ref<VehicleClass> vehicleClass_0;
    s32 field_4;
    String field_8;
    String field_10;
    String field_18;
    String field_20;
    String field_28;
    s32 field_30;
    Ref<char> sizedStoragePool_34;
    s32 field_38;
    Ref<char> sizedStoragePool_3C;
    AiDebug field_40;
    String field_48;
    u32 field_50;
    u8 unknown_54[0x4];
    u32 field_58;
};
static_assert(sizeof(Object_27) == 0x5C);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    Ref<VehicleClass> vehicleClass_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
struct AiGroupRecords {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(AiGroupRecords) == 0x10);
struct DeviceClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DeviceClass) == 0x4);
#pragma pack(pop)
}
