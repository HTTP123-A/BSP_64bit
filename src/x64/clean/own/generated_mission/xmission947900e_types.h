// xmission947900e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmission947900e {
#pragma pack(push, 1)
struct Object_1;
struct IntStringIntRecord;
struct Object_5;
struct SpawnRequest;
struct Object_6;
struct MissionLua;
struct Object_8;
struct LuaVariantVector;
struct Game;
struct Object_12;
struct Object_13;
struct SessionMessage66;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct VehicleClass;
struct Matrix;
struct Object_21;
struct Object_23;
struct Object_24;
struct PlaneSquadronTickableEntity;
struct SceneUnit;
struct SizedStoragePool;
struct ScenePropertyBagRef;
struct Object_29;
struct Object_30;
struct Object_31;
struct Bad_alloc_std;
struct CallbackOwner;
struct Object_33;
struct SpawnManager;
struct Object_36;
struct Object_37;
struct VehicleClassPartyRows;
struct Object_38;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct MissionLuaHost;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct IntStringIntRecord {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x4];
    s32 field_10;
    Ref<Object_1> field_14;
};
static_assert(sizeof(IntStringIntRecord) == 0x18);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<Object_29> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct SpawnRequest {
    u8 unknown_0[0x4];
    s32 classes;
    u8 unknown_8[0x74];
    s32 field_7C;
    u8 unknown_80[0x4];
    String field_84;
    u8 unknown_8C[0x4];
    s32 field_90;
    u8 unknown_94[0x2C];
    u8 field_C0;
    u8 unknown_C1[0xB];
    Object_5 field_CC;
};
static_assert(sizeof(SpawnRequest) == 0xDC);
struct Object_6 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_8 {
    u8 unknown_0[0xBC];
    Ref<SpawnRequest> spawnRequest_BC;
};
static_assert(sizeof(Object_8) == 0xC0);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_45> players[1];
    u8 unknown_18D0[0x1C];
    s32 localPlayer;
    u8 unknown_18F0[0x118];
    Ref<MissionLuaHost> scriptHost;
};
static_assert(sizeof(Game) == 0x1A0C);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct SessionMessage66 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    s32 field_1C;
    u16 field_20;
    u8 unknown_22[0x2];
    Object_12 field_24;
    s32 field_2C;
    s32 field_30;
    Object_13 field_34;
    u32 field_44;
    Ref<s32> field_48;
    s32 field_4C;
    s32 field_50;
    u16 field_54;
    u8 field_56;
    u8 unknown_57[0x1];
    s32 field_58;
};
static_assert(sizeof(SessionMessage66) == 0x5C);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_15) == 0x178);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_18) == 0x178);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(VehicleClass) == 0x8);
struct Matrix {
    float row;
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_21 {
    Ref<PlaneSquadronTickableEntity> planeSquadronTickableEntity_0;
    Ref<SceneUnit> sceneUnit_4;
    Matrix field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    u32 field_48;
    u8 unknown_4C[0x4];
    u32 field_50;
    u8 unknown_54[0x30];
    float field_84;
};
static_assert(sizeof(Object_21) == 0x88);
struct Object_23 {
    Ref<Object_24> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    Ref<SceneUnit> sceneUnit_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct PlaneSquadronTickableEntity {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0x90];
    Ref<SizedStoragePool> sizedStoragePool_154;
    s32 field_158;
    u8 unknown_15C[0x130];
    s32 field_28C;
};
static_assert(sizeof(PlaneSquadronTickableEntity) == 0x290);
struct SceneUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneUnit) == 0x4);
struct SizedStoragePool {
    u8 config[1];
    u8 unknown_1[0x3];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct ScenePropertyBagRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBagRef) == 0x4);
struct Object_29 {
    Ref<PlaneSquadronTickableEntity> planeSquadronTickableEntity_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    CallbackOwner field_10;
    u8 unknown_14[0x70];
    String field_84;
    u8 unknown_8C[0x4];
    s32 field_90;
    s32 field_94;
    s32 field_98;
    u8 unknown_9C[0x1C];
    String field_B8;
    u8 unknown_C0[0x10];
    s32 field_D0;
    s32 field_D4;
    s32 field_D8;
};
static_assert(sizeof(Object_33) == 0xDC);
struct SpawnManager {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
};
static_assert(sizeof(SpawnManager) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Object_37> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_37>> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct VehicleClassPartyRows {
    Ref<Object_40> field_0;
    s32 field_4;
};
static_assert(sizeof(VehicleClassPartyRows) == 0x8);
struct Object_38 {
    u8 unknown_0[0x10];
    s32 items_10[4096];
    VehicleClassPartyRows field_4010;
};
static_assert(sizeof(Object_38) == 0x4018);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_41) == 0x64);
struct Object_42 {
    u8 unknown_0[0x4];
    Ref<Object_44> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_43 {
    Ref<Object_42> field_0;
    Ref<Object_44> field_4;
    Ref<Object_42> field_8;
    Ref<Object_44> field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct Object_44 {
    Ref<Object_44> field_0;
    Ref<Object_44> field_4;
    Ref<Object_44> field_8;
    u32 field_C;
    u8 unknown_10[0xD];
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_44) == 0x20);
struct Object_45 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_45) == 0x2C);
struct MissionLuaHost {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaHost) == 0x4);
#pragma pack(pop)
}
