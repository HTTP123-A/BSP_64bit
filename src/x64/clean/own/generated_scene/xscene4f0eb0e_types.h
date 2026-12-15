// xscene4f0eb0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene4f0eb0e {
#pragma pack(push, 1)
struct SceneUnit;
struct Entity5C;
struct Object_3;
struct Object_5;
struct Object_6;
struct Game;
struct ScenePropertyBag;
struct SceneProperty;
struct Object_10;
struct Object_11;
struct CollisionNode;
struct Landscape;
struct Object_15;
struct Object_16;
struct SpawnPoint;
struct Object_17;
struct SceneHeader;
struct Object_19;
struct CharacterString;
struct Object_22;
struct Object_20;
struct Object_24;
struct Object_23;
struct SizedStoragePool;
struct SceneRecord;
struct SceneEnvironmentBlock;
struct VehicleClass;

struct SceneUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneUnit) == 0x4);
struct Entity5C {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity5C) == 0x4);
struct Object_3 {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(Object_3) == 0x15C);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x10];
    s32 field_10;
};
static_assert(sizeof(Object_6) == 0x14);
struct Game {
    u8 unknown_0[0x19CC];
    s32 world;
    u8 unknown_19D0[0x7C4];
    u8 field_2194;
    u8 unknown_2195[0x3];
};
static_assert(sizeof(Game) == 0x2198);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_10 {
    u8 unknown_0[0x154];
    String field_154;
};
static_assert(sizeof(Object_10) == 0x15C);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct CollisionNode {
    s32 field_0;
    u8 unknown_4[0x48];
    Ref<Landscape> landscape_4C;
};
static_assert(sizeof(CollisionNode) == 0x50);
struct Landscape {
    u32 table;
    u8 unknown_4[0xC];
    s32 entityMatrix74;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x8C];
    s32 vptr344;
    s32 vec368;
    u8 unknown_BC[0x8];
    s32 field_C4;
    u8 unknown_C8[0x8C];
    String field_154;
    u8 unknown_15C[0x14];
    s32 field_170;
    u8 unknown_174[0x70];
    CollisionNode field_1E4;
    u8 unknown_234[0x110];
    s32 field_344;
    float field_348;
    float field_34C;
    float field_350;
    float field_354;
    float field_358;
    float field_35C;
    Ref<CollisionNode> collisionNode_360;
    u8 unknown_364[0x4];
    s32 field_368;
    s32 field_36C;
    s32 field_370;
    u8 unknown_374[0x4];
    s32 field_378;
    s32 field_37C;
    s32 field_380;
    u8 unknown_384[0x40];
    s32 field_3C4;
    s32 field_3C8;
    s32 field_3CC;
    u8 unknown_3D0[0x4];
    s32 field_3D4;
    u8 unknown_3D8[0xC];
    s32 field_3E4;
    u8 unknown_3E8[0xC];
    s32 field_3F4;
    s32 field_3F8;
    s32 field_3FC;
    s32 field_400;
    s32 field_404;
    s32 field_408;
    u8 unknown_40C[0x8];
    s32 field_414;
    u8 unknown_418[0xC];
    s32 field_424;
    s32 field_428;
    s32 field_42C;
};
static_assert(sizeof(Landscape) == 0x430);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct SpawnPoint {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0x8C];
    String field_154;
    u8 unknown_15C[0x14];
    s32 field_170;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    Object_15 field_310;
    Object_16 field_31C;
    Object_16 field_328;
};
static_assert(sizeof(SpawnPoint) == 0x334);
struct Object_17 {
    Ref<Object_17> field_0;
    Ref<Object_17> field_4;
    Ref<Object_17> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_17) == 0x18);
struct SceneHeader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneHeader) == 0x4);
struct Object_19 {
    u8 unknown_0[0x904];
    u8 field_904;
    u8 unknown_905[0x3];
    Ref<VehicleClass> vehicleClass_908;
    u8 unknown_90C[0x74];
    String field_980;
    Ref<VehicleClass> vehicleClass_988;
    Ref<VehicleClass> vehicleClass_98C;
    SceneHeader field_990;
    u8 unknown_994[0x670];
    float field_1004;
    float field_1008;
    float field_100C;
    float field_1010;
};
static_assert(sizeof(Object_19) == 0x1014);
struct CharacterString {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CharacterString) == 0x4);
struct Object_22 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<Object_23> field_8;
    u8 unknown_C[0x8];
    Ref<Object_23> field_14;
    CharacterString field_18;
    u8 field_1C;
    u8 unknown_1D[0xF];
    s32 field_2C;
    u32 field_30;
    u8 items_34[5];
    u8 unknown_39[0x3];
};
static_assert(sizeof(Object_20) == 0x3C);
struct Object_24 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    u8 items_4[5];
    u8 unknown_9[0xF];
    u32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SceneRecord {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(SceneRecord) == 0x8);
struct SceneEnvironmentBlock {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneEnvironmentBlock) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
