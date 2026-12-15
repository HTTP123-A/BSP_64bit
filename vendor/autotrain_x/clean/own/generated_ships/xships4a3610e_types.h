// xships4a3610e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships4a3610e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct ShipIdleActors;
struct Object_7;
struct Object_8;
struct TrafficWeights;
struct Object_12;
struct BSP;
struct Object_9;
struct Object_14;
struct VehicleClass;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct SceneEnumDecl;
struct VehicleVisualClass;
struct Object_25;
struct Object_26;
struct Object_27;
struct WeightedIndex;
struct EnumTable;

struct Object_2 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_18> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct ShipIdleActors {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x18];
    Ref<Object_7> field_20;
    s32 field_24;
    Object_2 field_28;
    s32 field_38;
    u8 field_3C;
    u8 unknown_3D[0x3];
    u32 field_40;
    Ref<s32> field_44;
    s32 field_48;
    s32 field_4C;
    Object_3 field_50;
    s32 field_58;
    s32 field_5C;
    Object_4 field_60;
    s32 field_68;
    s32 field_6C;
    Object_5 field_70;
    Object_6 field_80;
    u8 field_94;
    u8 unknown_95[0x3];
};
static_assert(sizeof(ShipIdleActors) == 0x98);
struct Object_7 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x3C2];
    Ref<Object_14> field_538;
};
static_assert(sizeof(Object_7) == 0x53C);
struct Object_8 {
    Ref<Object_12> field_0;
    Ref<Object_18> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct TrafficWeights {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TrafficWeights) == 0x4);
struct Object_12 {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_18> field_8;
    u32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct BSP {
    Ref<Object_18> model;
};
static_assert(sizeof(BSP) == 0x4);
struct Object_9 {
    Ref<Object_18> field_0;
    u32 field_4;
    Ref<Object_17> field_8;
    Ref<Object_16> field_C;
    u32 field_10;
    u32 field_14;
    Ref<Object_26> field_18;
    Ref<Object_27> field_1C;
    s32 field_20;
    String field_24;
    u8 field_2C;
    u8 unknown_2D[0x3];
    u32 field_30;
    Ref<s32> field_34;
    Ref<Object_19> field_38;
    s32 field_3C;
    u32 field_40;
    Ref<s32> field_44;
    Ref<Object_21> field_48;
    s32 field_4C;
    TrafficWeights field_50;
    s32 field_54;
    Ref<Object_20> field_58;
    s32 field_5C;
    TrafficWeights field_60;
    s32 field_64;
    Ref<Object_22> field_68;
    s32 field_6C;
    Ref<Object_2> field_70;
    Ref<Object_18> field_74;
    u32 field_78;
    u32 field_7C;
    Ref<String> field_80;
    Ref<String> field_84;
    s32 field_88;
    Ref<Object_17> field_8C;
    s32 field_90;
    Object_12 field_94;
    s32 field_A4;
    Ref<Object_12> field_A8;
    Ref<Object_18> field_AC;
    u32 field_B0;
    BSP field_B4;
    Ref<Object_25> field_B8;
    u8 unknown_BC[0x4];
    Ref<Object_25> field_C0;
    u32 field_C4;
    u8 unknown_C8[0x4];
    u32 field_CC;
    u8 unknown_D0[0x4];
    u32 field_D4;
    u8 unknown_D8[0x4];
    u32 field_DC;
    u8 unknown_E0[0x4];
    u32 field_E4;
    u8 unknown_E8[0x4];
    u32 field_EC;
    u8 unknown_F0[0x4];
    u32 field_F4;
};
static_assert(sizeof(Object_9) == 0xF8);
struct Object_14 {
    u8 unknown_0[0x700];
    s32 field_700;
    s32 field_704;
};
static_assert(sizeof(Object_14) == 0x708);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_16 {
    Ref<Object_16> field_0;
    u8 unknown_4[0x8];
    Ref<VehicleClass> vehicleClass_C;
    float field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u32 field_0;
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct SceneEnumDecl {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEnumDecl) == 0x4);
struct VehicleVisualClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleVisualClass) == 0x4);
struct Object_25 {
    Ref<Object_25> field_0;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(Object_25) == 0x18);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct WeightedIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeightedIndex) == 0x4);
struct EnumTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumTable) == 0x4);
#pragma pack(pop)
}
