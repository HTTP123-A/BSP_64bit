// xaia0dc10_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia0dc10_lc1g {
#pragma pack(push, 1)
struct AiDebug;
struct AiGroup;
struct Object_3;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Ai;
struct Object_10;
struct Object_11;
struct Object_12;
struct VehicleClass;

struct AiDebug {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(AiDebug) == 0x8);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
struct Object_3 {
    u32 field_0;
    String field_4;
    String field_C;
    s32 field_14;
    Ref<char> sizedStoragePool_18;
    u32 field_1C;
    Ref<Ref<Object_6>> field_20;
    Ref<Object_7> field_24;
    s32 field_28;
    u32 field_2C;
    Ref<s32> field_30;
    Ref<Object_8> field_34;
    s32 field_38;
    String field_3C;
    AiDebug field_44;
    u32 field_4C;
    Ref<Object_5> field_50;
    Ref<Object_5> field_54;
    s32 field_58;
    float field_5C;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    s32 field_6C;
    u32 field_70;
    Ref<Ref<Object_6>> field_74;
    s32 field_78;
    s32 field_7C;
    AiGroup field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    AiDebug field_90;
    AiDebug field_98;
    String field_A0;
    String field_A8;
    AiDebug field_B0;
    s32 field_B8;
    AiDebug field_BC;
    u32 field_C4;
    s32 field_C8;
    s32 field_CC;
    s32 field_D0;
    Ref<AiDebug> aiDebug_D4;
    AiDebug field_D8;
    u8 unknown_E0[0x18];
    float field_F8;
};
static_assert(sizeof(Object_3) == 0xFC);
struct Object_5 {
    Ref<VehicleClass> vehicleClass_0[1];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0xB0];
    s32 field_124;
};
static_assert(sizeof(Object_6) == 0x128);
struct Object_7 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Ai {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Ai) == 0x4);
struct Object_10 {
    u8 unknown_0[0x50];
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_10) == 0x58);
struct Object_11 {
    Ref<Object_6> field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_11) == 0x20);
struct Object_12 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
