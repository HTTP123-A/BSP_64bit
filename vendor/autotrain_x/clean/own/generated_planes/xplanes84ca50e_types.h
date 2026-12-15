// xplanes84ca50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes84ca50e {
#pragma pack(push, 1)
struct VehicleClass;
struct SmallReconPlaneUnitInstance;
struct Unit;
struct SmallReconPlane;
struct UnitList;
struct Object_5;
struct Object_7;
struct CommandTarget;
struct PlaneSquadronCommandBlock;
struct PlaneSquadron;
struct SquadronAutoTarget;
struct Object_12;
struct Object_13;
struct Object_14;
struct Entity;
struct Object_16;

struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct SmallReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SmallReconPlaneUnitInstance) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct SmallReconPlane {
    u8 unknown_0[0x30];
    Ref<Object_5> field_30;
};
static_assert(sizeof(SmallReconPlane) == 0x34);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_5 {
    u8 unknown_0[0x114];
    UnitList field_114;
    Ref<Object_7> field_118;
};
static_assert(sizeof(Object_5) == 0x11C);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    Ref<SmallReconPlane> smallReconPlane_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct PlaneSquadronCommandBlock {
    u32 table;
    u8 unknown_4[0x18];
    s32 field_1C;
    u8 unknown_20[0x18];
    Ref<SquadronAutoTarget> squadronAutoTarget_38;
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x16];
    Ref<Entity> entity_54;
    CommandTarget field_58;
    u8 unknown_5C[0x110];
    Ref<Entity> entity_16C;
    u8 unknown_170[0x1C];
    CommandTarget field_18C;
    u8 unknown_190[0x94];
    Ref<PlaneSquadron> planeSquadron_224;
    u8 field_228;
    u8 unknown_229[0x3];
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x22C);
struct PlaneSquadron {
    u8 unknown_0[0x35C];
    Ref<Object_16> field_35C;
    u8 unknown_360[0x4];
    s32 field_364;
    u8 unknown_368[0x68];
    Ref<Object_12> carrier;
};
static_assert(sizeof(PlaneSquadron) == 0x3D4);
struct SquadronAutoTarget {
    u8 unknown_0[0x3E];
    u8 field_3E;
    u8 unknown_3F[0x1];
};
static_assert(sizeof(SquadronAutoTarget) == 0x40);
struct Object_12 {
    u8 unknown_0[0xC24];
    u8 field_C24;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Object_12) == 0xC28);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_14) == 0x1FE8);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
