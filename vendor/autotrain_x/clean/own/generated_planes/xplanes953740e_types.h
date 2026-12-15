// xplanes953740e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes953740e {
#pragma pack(push, 1)
struct RefCountedPointerArray;
struct RefMemberSet;
struct Object_5;
struct IntrusiveList;
struct VehicleClass;
struct DummyTargetVehicle;
struct Vector3f;
struct Vector3;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct VehicleClassModelData;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct PilotBot;
struct Object_24;
struct Object_25;

struct RefCountedPointerArray {
    s32 field_0;
};
static_assert(sizeof(RefCountedPointerArray) == 0x4);
struct RefMemberSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefMemberSet) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct IntrusiveList {
    s32 field_0;
    Ref<Object_16> field_4;
    Ref<Object_17> field_8;
};
static_assert(sizeof(IntrusiveList) == 0xC);
struct VehicleClass {
    s32 vtable;
    u8 unknown_4[0x68];
    s32 field_6C;
    u8 unknown_70[0x4];
    String field_74;
    u8 unknown_7C[0x4];
    Ref<Object_19> field_80;
    u8 unknown_84[0x10];
    RefCountedPointerArray field_94;
    u8 unknown_98[0x1C];
    Ref<Object_22> field_B4;
    u8 unknown_B8[0x4];
    Ref<VehicleClassModelData> vehicleClassModelData_BC;
    u8 unknown_C0[0x14];
    Ref<Object_20> picture;
    u8 unknown_D8[0x4];
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    RefMemberSet field_E8;
    u8 unknown_EC[0x24];
    Object_5 field_110;
    u8 unknown_120[0x8];
    IntrusiveList field_128;
};
static_assert(sizeof(VehicleClass) == 0x134);
struct DummyTargetVehicle {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x54C];
    float field_654;
    float field_658;
    float field_65C;
};
static_assert(sizeof(DummyTargetVehicle) == 0x660);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector3 {
    float field_0;
};
static_assert(sizeof(Vector3) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Vector3 field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    Vector3f field_3C;
};
static_assert(sizeof(Object_9) == 0x48);
struct Object_11 {
    s32 field_0;
    Ref<Object_12> field_4;
    Ref<Object_13> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_13> field_0;
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_17> field_0;
    Ref<Object_16> field_4;
    Ref<Object_11> field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct VehicleClassModelData {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClassModelData) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct PilotBot {
    u8 unknown_0[0x4];
    Ref<Object_24> field_4;
};
static_assert(sizeof(PilotBot) == 0x8);
struct Object_24 {
    u8 unknown_0[0x184];
    u8 field_184;
    u8 unknown_185[0x3];
};
static_assert(sizeof(Object_24) == 0x188);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
#pragma pack(pop)
}
