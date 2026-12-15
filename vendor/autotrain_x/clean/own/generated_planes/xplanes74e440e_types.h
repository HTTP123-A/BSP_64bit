// xplanes74e440e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes74e440e {
#pragma pack(push, 1)
struct PlaneUnit;
struct MReconPlane;
struct MLargeReconPlane;
struct VehicleClass;
struct LargeReconPlaneUnitInstance;
struct Unit;
struct UnitList;
struct Object_7;
struct Object_9;
struct ReconPlane;
struct Object_11;
struct LargeReconPlane;
struct Object_13;
struct AirOpsHolder;
struct Object_15;
struct AirOpsBlock;
struct Object_17;
struct Object_18;

struct PlaneUnit {
    u8 unknown_0[0x30];
    Ref<Object_7> field_30;
    u8 unknown_34[0x8CC];
    s32 field_900;
};
static_assert(sizeof(PlaneUnit) == 0x904);
struct MReconPlane {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(MReconPlane) == 0xC8);
struct MLargeReconPlane {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(MLargeReconPlane) == 0xC8);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct LargeReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LargeReconPlaneUnitInstance) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_7 {
    u8 unknown_0[0x54];
    UnitList field_54;
    Ref<Object_9> field_58;
    u8 unknown_5C[0x70];
    UnitList field_CC;
    Ref<Object_9> field_D0;
};
static_assert(sizeof(Object_7) == 0xD4);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    Ref<PlaneUnit> planeUnit_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct ReconPlane {
    u8 unknown_0[0x30];
    Ref<Object_11> field_30;
};
static_assert(sizeof(ReconPlane) == 0x34);
struct Object_11 {
    u8 unknown_0[0x108];
    UnitList field_108;
    Ref<Object_9> field_10C;
};
static_assert(sizeof(Object_11) == 0x110);
struct LargeReconPlane {
    u8 unknown_0[0x30];
    Ref<Object_13> field_30;
};
static_assert(sizeof(LargeReconPlane) == 0x34);
struct Object_13 {
    u8 unknown_0[0x120];
    UnitList field_120;
    Ref<Object_9> field_124;
};
static_assert(sizeof(Object_13) == 0x128);
struct AirOpsHolder {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u8 unknown_8[0x80];
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
};
static_assert(sizeof(AirOpsHolder) == 0x98);
struct Object_15 {
    u8 unknown_0[0x7C];
    Ref<Object_18> field_7C;
};
static_assert(sizeof(Object_15) == 0x80);
struct AirOpsBlock {
    u8 unknown_0[0x8];
    Ref<Object_17> field_8;
    u8 unknown_C[0x9C];
    s32 field_A8;
    s32 field_AC;
};
static_assert(sizeof(AirOpsBlock) == 0xB0);
struct Object_17 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
