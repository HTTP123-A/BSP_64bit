// xplanes6c6b40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes6c6b40e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct AirOpsCallbackList;
struct Object_5;
struct Object_6;
struct AirOpsBlock;
struct Object_7;
struct Object_8;
struct Object_9;
struct CharacterString;
struct Logic_error_std;
struct AirOpsCallbackList8888;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct AirOpsStockSnapshot;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct CG;
struct VehicleClass;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct AirOpsCallbackList {
    s32 field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(AirOpsCallbackList) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct AirOpsBlock {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_2 field_10;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 field_34;
    u8 unknown_35[0x3];
    s32 field_38;
    s32 field_3C;
    Object_3 field_40;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    AirOpsCallbackList field_5C;
    u8 unknown_74[0x8];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
    u8 field_94;
    u8 unknown_95[0x3];
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    u8 unknown_A4[0x4];
    s32 field_A8;
    s32 field_AC;
    s32 field_B0;
    Object_5 field_B4;
    AirOpsCallbackList field_C0;
    u8 unknown_D8[0x8];
    u8 field_E0;
    u8 field_E1;
    u8 unknown_E2[0x2];
    s32 field_E4;
    s32 field_E8;
    Object_6 field_EC;
    float field_F8;
};
static_assert(sizeof(AirOpsBlock) == 0xFC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    Ref<Object_7> field_0;
    Ref<Object_9> field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Ref<Object_9>> field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct AirOpsCallbackList8888 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsCallbackList8888) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_16) == 0x14);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_17) == 0x18);
struct AirOpsStockSnapshot {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_13 field_8;
    u8 unknown_14[0x4];
    Object_15 field_18;
};
static_assert(sizeof(AirOpsStockSnapshot) == 0x24);
struct Object_19 {
    u8 unknown_0[0xC];
    Ref<Object_22> field_C;
    u8 unknown_10[0x34];
    Ref<Object_20> field_44;
    u32 field_48;
    s32 field_4C;
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
};
static_assert(sizeof(Object_19) == 0x5C);
struct Object_20 {
    Ref<Object_20> field_0;
    u8 unknown_4[0x4];
    Ref<VehicleClass> vehicleClass_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_20) == 0x14);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<VehicleClass> vehicleClass_4;
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0x14];
    Ref<Object_25> field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_23) == 0x30);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u8 unknown_E[0x2];
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_25) == 0x178);
struct CG {
    s32 vtable;
};
static_assert(sizeof(CG) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
