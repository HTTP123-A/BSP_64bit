// xplanes7d7a10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7d7a10e {
#pragma pack(push, 1)
struct OwnedPtrHolder;
struct Object_2;
struct PlaneFlightController;
struct Object_4;
struct Vector3f;
struct Object_6;
struct MPlaneFighter;
struct VehicleClass;
struct PlaneSubRecord;
struct PlaneSubBlock;
struct CallbackOwner;
struct FollowObserverMember;
struct PlaneNeighbours;
struct PlaneEngineBase;
struct Object_15;
struct RetainedReference;
struct PlaneEngine;
struct Object_18;
struct PointEffect;
struct Object_20;
struct Object_21;
struct Object_22;
struct PlaneRecord;
struct PlaneActuatorBlock;
struct Object_25;
struct TickSubnode;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;

struct OwnedPtrHolder {
    s32 field_0;
    u8 unknown_4[0xC];
    Ref<Object_2> field_10;
};
static_assert(sizeof(OwnedPtrHolder) == 0x14);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct PlaneFlightController {
    s32 field_0;
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
    Ref<Object_4> field_8;
    s32 field_C;
    Ref<Object_6> field_10;
    u8 field_14;
    u8 unknown_15[0x77];
    float field_8C;
    float field_90;
    u8 unknown_94[0x4];
    float field_98;
    float field_9C;
    u8 unknown_A0[0xC];
    float field_AC;
    u8 unknown_B0[0x40];
    float field_F0;
    float field_F4;
    float field_F8;
    s32 field_FC;
};
static_assert(sizeof(PlaneFlightController) == 0x100);
struct Object_4 {
    u8 unknown_0[0x538];
    s32 field_538;
};
static_assert(sizeof(Object_4) == 0x53C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_6 {
    u32 table;
    u8 unknown_4[0x84];
    float field_88;
    float field_8C;
    float field_90;
    u8 unknown_94[0x10];
    u8 field_A4;
    u8 unknown_A5[0x1B];
    float field_C0;
    u8 field_C4;
    u8 unknown_C5[0x3];
    float field_C8;
    float field_CC;
};
static_assert(sizeof(Object_6) == 0xD0);
struct MPlaneFighter {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x40];
    Ref<VehicleClass> vehicleClass_354;
    u8 unknown_358[0x34];
    s32 field_38C;
    u8 unknown_390[0x39C];
    s32 field_72C;
    u8 unknown_730[0x37C];
    s32 field_AAC;
};
static_assert(sizeof(MPlaneFighter) == 0xAB0);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct PlaneSubRecord {
    float field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    float field_8;
};
static_assert(sizeof(PlaneSubRecord) == 0xC);
struct PlaneSubBlock {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(PlaneSubBlock) == 0x44);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct PlaneNeighbours {
    s32 field_0;
    u8 unknown_4[0x18];
    CallbackOwner field_1C;
    u8 unknown_20[0x10];
    s32 field_30;
    u8 unknown_34[0x8];
    CallbackOwner field_3C;
    u8 unknown_40[0x10];
    s32 field_50;
    u8 unknown_54[0x8];
    CallbackOwner field_5C;
    u8 unknown_60[0x10];
    s32 field_70;
    u8 unknown_74[0x28];
    FollowObserverMember field_9C;
};
static_assert(sizeof(PlaneNeighbours) == 0xA0);
struct PlaneEngineBase {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_15> field_8;
    u8 unknown_C[0xC];
    float field_18;
    u8 unknown_1C[0x8];
    float field_24;
};
static_assert(sizeof(PlaneEngineBase) == 0x28);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct RetainedReference {
    Ref<Object_22> field_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct PlaneEngine {
    u8 unknown_0[0x4];
    RetainedReference field_4;
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PlaneEngine) == 0xC);
struct Object_18 {
    u32 table;
    Ref<Vec3> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x490];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_20> field_538;
};
static_assert(sizeof(Object_18) == 0x53C);
struct PointEffect {
    Ref<Object_18> field_0;
    s32 field_4;
};
static_assert(sizeof(PointEffect) == 0x8);
struct Object_20 {
    u8 unknown_0[0x220];
    Ref<Object_21> field_220;
};
static_assert(sizeof(Object_20) == 0x224);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_22) == 0xC);
struct PlaneRecord {
    s32 nx;
    s32 ny;
    s32 nz;
    float field_C;
    float extra;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(PlaneRecord) == 0x20);
struct PlaneActuatorBlock {
    s32 movingAny;
    s32 channelB;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 channelA;
    Ref<Object_25> field_1C;
    Ref<Object_30> field_20;
    s32 field_24;
    u8 field_28;
    u8 field_29;
    u8 unknown_2A[0x2];
    float channelC;
    u8 field_30;
    u8 unknown_31[0x3];
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    u8 field_44;
    u8 field_45;
    u8 unknown_46[0x2];
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    u8 field_60;
    u8 field_61;
    u8 unknown_62[0x2];
    float field_64;
    u8 field_68;
    u8 unknown_69[0x3];
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(PlaneActuatorBlock) == 0x80);
struct Object_25 {
    u8 unknown_0[0x360];
    Ref<Object_28> field_360;
    u8 unknown_364[0x1D4];
    Ref<Object_32> field_538;
};
static_assert(sizeof(Object_25) == 0x53C);
struct TickSubnode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnode) == 0x4);
struct Object_28 {
    u8 unknown_0[0x160];
    Ref<Object_29> field_160;
};
static_assert(sizeof(Object_28) == 0x164);
struct Object_29 {
    u8 unknown_0[0xC];
    Ref<Object_30> field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    u8 unknown_0[0x130];
    Ref<Object_31> field_130;
};
static_assert(sizeof(Object_30) == 0x134);
struct Object_31 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_31) == 0x30);
struct Object_32 {
    u8 unknown_0[0x5C8];
    float field_5C8;
    float field_5CC;
    float field_5D0;
    u8 field_5D4;
    u8 unknown_5D5[0x3];
    float field_5D8;
    float field_5DC;
    float field_5E0;
    u8 field_5E4;
    u8 unknown_5E5[0x3];
    float field_5E8;
    float field_5EC;
    float field_5F0;
    u8 field_5F4;
    u8 unknown_5F5[0x3];
};
static_assert(sizeof(Object_32) == 0x5F8);
#pragma pack(pop)
}
