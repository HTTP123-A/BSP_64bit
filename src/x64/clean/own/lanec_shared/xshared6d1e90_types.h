// xshared6d1e90_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared6d1e90 {
#pragma pack(push, 1)
struct DummyTargetVehicle;
struct AirOpsBlock;
struct AirField;
struct Object_4;
struct Object_5;
struct AirFieldCollision;
struct Object_7;
struct Vector3f;
struct EntityPose;
struct Object_10;
struct CriticalSection;
struct AirFieldLockSingleton;
struct MarkerInstance;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct SubmarineUnit;
struct Battleship;
struct Object_21;

struct DummyTargetVehicle {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(DummyTargetVehicle) == 0x64);
struct AirOpsBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsBlock) == 0x4);
struct AirField {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x5];
    u8 field_5D;
    u8 unknown_5E[0x36];
    float field_94;
    u8 unknown_98[0x4];
    float field_9C;
    u8 unknown_A0[0x28];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x624];
    AirOpsBlock hangar;
};
static_assert(sizeof(AirField) == 0x730);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    s32 field_0;
    u8 unknown_4[0xF8];
    s32 field_FC;
};
static_assert(sizeof(Object_5) == 0x100);
struct AirFieldCollision {
    u8 unknown_0[0x20];
    Ref<EntityPose> entityPose_20;
};
static_assert(sizeof(AirFieldCollision) == 0x24);
struct Object_7 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x1C];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_10 {
    u8 unknown_0[0x18CC];
    Ref<Object_21> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_10) == 0x18F0);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct AirFieldLockSingleton {
    s32 field_0;
    CriticalSection field_4;
};
static_assert(sizeof(AirFieldLockSingleton) == 0x8);
struct MarkerInstance {
    s32 owner04;
    u8 unknown_4[0x14];
    Ref<Object_14> phase1c;
};
static_assert(sizeof(MarkerInstance) == 0x1C);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_15> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    Ref<Object_15> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    Ref<Object_18> field_4;
    Ref<Object_18> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_18) == 0x14);
struct SubmarineUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SubmarineUnit) == 0x4);
struct Battleship {
    u8 unknown_0[0x1050];
    float field_1050;
};
static_assert(sizeof(Battleship) == 0x1054);
struct Object_21 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_21) == 0x2C);
#pragma pack(pop)
}
