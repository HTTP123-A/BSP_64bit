// xplanes7beee0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes7beee0 {
#pragma pack(push, 1)
struct Matrix;
struct LiveEffectReferences;
struct PlaneEngineList;
struct Plane;
struct ReconPlaneUnitInstance;
struct Object_6;
struct EntityPose;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct WeaponController;
struct Object_15;
struct SceneNode;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct PointEffect;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_29;
struct SizedStoragePool;
struct Object_31;
struct Object_32;
struct Object_33;
struct VehicleClass;
struct ScenePropertyBag;
struct EntityHandleTable;
struct PlaneSquadron;
struct Object_38;
struct PlaneUnitInstance;
struct MPlaneBomber;
struct Unit;
struct Vector3f;
struct GameplayModifiers;
struct Object_44;
struct PlaneDyn;
struct MPlaneFighter;
struct CallbackOwner;
struct AirOpsHolder;
struct Object_49;
struct PlaneControlSurface;

struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
    u8 unknown_1C[0x14];
    float place;
    float field_34;
    float field_38;
    u8 unknown_3C[0x4];
    u8 field_40;
    u8 unknown_41[0x4B];
    u8 field_8C;
    u8 unknown_8D[0x23];
    Ref<Object_22> field_B0;
    u8 unknown_B4[0xC];
    float field_C0;
};
static_assert(sizeof(Matrix) == 0xC4);
struct LiveEffectReferences {
    Ref<Object_27> field_0;
};
static_assert(sizeof(LiveEffectReferences) == 0x4);
struct PlaneEngineList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneEngineList) == 0x4);
struct Plane {
    u8 unknown_0[0x8];
    Ref<Object_6> unit;
    Ref<Object_44> distance;
    Ref<PlaneDyn> planeDyn_10;
    u8 unknown_14[0x4];
    float paletteRetains;
    float paletteModelsRemaining;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 unknown_30[0x18];
    Ref<Object_38> parts;
    u8 unknown_4C[0x11];
    u8 dead;
    u8 removed;
    u8 unknown_5F[0x1D];
    s32 field_7C;
    u32 field_80;
    u8 unknown_84[0x8];
    float field_8C;
    u8 unknown_90[0x30];
    Ref<Object_32> scene;
    u8 unknown_C4[0x38];
    s32 worldPosition;
    u8 unknown_100[0x98];
    u8 field_198;
    u8 unknown_199[0x30B];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_26> field_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_31> wheels;
    u8 unknown_730[0x1D0];
    s32 field_900;
    u8 unknown_904[0x70];
    Ref<Object_38> items_974[47];
    LiveEffectReferences field_A30;
    Ref<Object_26> field_A34;
    u8 unknown_A38[0x78];
    u32 field_AB0;
    u8 unknown_AB4[0xFC];
    float field_BB0;
    float field_BB4;
    float field_BB8;
    float field_BBC;
    float field_BC0;
    u8 unknown_BC4[0x8];
    float field_BCC;
    float field_BD0;
    float field_BD4;
    u8 unknown_BD8[0x10];
    float field_BE8;
    float field_BEC;
    float field_BF0;
    u8 unknown_BF4[0xD];
    u8 field_C01;
    u8 unknown_C02[0xE];
    float field_C10;
    float field_C14;
    u8 unknown_C18[0x1E];
    u8 field_C36;
    u8 field_C37;
    u8 unknown_C38[0x1];
    u8 field_C39;
    u8 unknown_C3A[0x2];
    float lostDragTimer;
    u8 unknown_C40[0x14];
    Ref<VehicleClass> ordnance;
    u8 unknown_C58[0x40];
    PlaneEngineList field_C98;
};
static_assert(sizeof(Plane) == 0xC9C);
struct ReconPlaneUnitInstance {
    u8 unknown_0[0x30];
    float field_30;
    u8 unknown_34[0x160];
    s32 field_194;
    u8 unknown_198[0x30];
    u8 field_1C8;
    u8 unknown_1C9[0x7];
    Matrix field_1D0;
    u8 unknown_294[0xD0];
    Matrix field_364;
    u8 unknown_428[0x15C];
    float field_584;
    u8 unknown_588[0x14];
    float field_59C;
    u8 unknown_5A0[0x14];
    float field_5B4;
    u8 unknown_5B8[0x14];
    float field_5CC;
    u8 unknown_5D0[0x20];
    s32 field_5F0;
    u8 unknown_5F4[0x14];
    float field_608;
    float field_60C;
    float field_610;
    Matrix field_614;
    float field_6D8;
    float field_6DC;
    float field_6E0;
    float field_6E4;
    u8 unknown_6E8[0x2];
    u8 field_6EA;
    u8 unknown_6EB[0xB5];
    Plane field_7A0;
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0x143C);
struct Object_6 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_138[0x56C];
    float field_6A4;
    float field_6A8;
    float field_6AC;
    u8 unknown_6B0[0x160];
    float field_810;
    float field_814;
    float field_818;
    u8 unknown_81C[0x3D8];
    Ref<AirOpsHolder> airOpsHolder_BF4;
    u8 unknown_BF8[0x6C];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(Object_6) == 0xC6C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
};
static_assert(sizeof(EntityPose) == 0x190);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    Ref<Object_12> field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    float field_0;
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    Ref<Object_49> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct WeaponController {
    u8 unknown_0[0x974];
    Object_14 field_974;
    u8 unknown_97C[0x18];
    s32 field_994;
};
static_assert(sizeof(WeaponController) == 0x998);
struct Object_15 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_17 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x8];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x10];
    u8 field_5C;
    u8 unknown_5D[0x4];
    u8 field_61;
    u8 unknown_62[0x66];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_17) == 0x110);
struct Object_18 {
    Ref<PlaneControlSurface> planeControlSurface_0;
    u32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<PlaneControlSurface> planeControlSurface_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<PlaneControlSurface> planeControlSurface_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<PlaneControlSurface> planeControlSurface_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x61];
    u8 field_61;
    u8 unknown_62[0x2];
};
static_assert(sizeof(Object_22) == 0x64);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct PointEffect {
    u32 table;
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x140];
    s32 field_140;
    u8 unknown_144[0xF0];
    Ref<Object_25> field_234;
    s32 field_238;
    s32 field_23C;
};
static_assert(sizeof(Object_26) == 0x240);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_29 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_29) == 0x1FE8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_31 {
    u8 unknown_0[0x38];
    s32 field_38;
};
static_assert(sizeof(Object_31) == 0x3C);
struct Object_32 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_33 {
    u8 unknown_0[0xC];
    Ref<VehicleClass> vehicleClass_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x110];
    u16 field_110;
    u8 unknown_112[0xE];
    s32 field_120;
    Ref<VehicleClass> vehicleClass_124;
};
static_assert(sizeof(ScenePropertyBag) == 0x128);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct PlaneSquadron {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSquadron) == 0x4);
struct Object_38 {
    u8 unknown_0[0x44];
    Ref<Object_38> field_44;
};
static_assert(sizeof(Object_38) == 0x48);
struct PlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneUnitInstance) == 0x4);
struct MPlaneBomber {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MPlaneBomber) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Vector3f) == 0x14);
struct GameplayModifiers {
    u8 unknown_0[0x124];
    s32 field_124;
};
static_assert(sizeof(GameplayModifiers) == 0x128);
struct Object_44 {
    u8 unknown_0[0x1C8];
    float field_1C8;
    u8 unknown_1CC[0x30];
    float field_1FC;
};
static_assert(sizeof(Object_44) == 0x200);
struct PlaneDyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneDyn) == 0x4);
struct MPlaneFighter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MPlaneFighter) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(CallbackOwner) == 0x18);
struct AirOpsHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOpsHolder) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct PlaneControlSurface {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneControlSurface) == 0x4);
#pragma pack(pop)
}
