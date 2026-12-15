// xscene7f84e0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7f84e0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct ProfileCheckpointRecord;
struct ProfileBonusRecord;
struct Object_7;
struct Bad_alloc_std;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct BSP;
struct Party;
struct Object_15;
struct ReconList;
struct SensorEntryList;
struct Matrix;
struct Object_20;
struct RocketProjectile;
struct EffectHandle;
struct Rocket;
struct Object_23;
struct Math;
struct HitRecord;
struct Vector3f;
struct Object_27;
struct EntityPose;
struct Recon;
struct Object_30;
struct Object_31;
struct Object_32;
struct RocketClass;
struct Object_34;
struct SceneNode;
struct TurnPathPlanner;
struct Object_37;
struct Object_38;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x15];
    u8 field_29;
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Object_3) == 0x2C);
struct ProfileCheckpointRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProfileCheckpointRecord) == 0x4);
struct ProfileBonusRecord {
    u8 unknown_0[0x1C];
    s32 field_1C;
    Ref<Object_7> field_20;
};
static_assert(sizeof(ProfileBonusRecord) == 0x24);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_9 {
    float field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_12) == 0x14);
struct BSP {
    s32 model;
    s32 order;
    s32 field_8;
    u8 unknown_C[0x8];
    float count;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 unknown_30[0x4];
    float field_34;
};
static_assert(sizeof(BSP) == 0x38);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
struct Object_15 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x18A0];
    Ref<Object_37> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xDC];
    s32 field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
};
static_assert(sizeof(Object_15) == 0x1FE8);
struct ReconList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconList) == 0x4);
struct SensorEntryList {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(SensorEntryList) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float up;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float forward;
    float field_24;
    float field_28;
};
static_assert(sizeof(Matrix) == 0x2C);
struct Object_20 {
    s32 field_0;
    Ref<RocketClass> rocketClass_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4C];
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
};
static_assert(sizeof(Object_20) == 0x78);
struct RocketProjectile {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    Ref<EffectHandle> effectHandle_28;
    u8 unknown_2C[0x1C];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x8];
    s32 field_54;
    u8 unknown_58[0x1C];
    Matrix field_74;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x14];
    s32 field_C4;
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x63];
    s32 field_170;
    u8 unknown_174[0x10];
    u8 field_184;
    u8 unknown_185[0x5F];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    Object_20 field_310;
    u8 unknown_388[0x5C];
    s32 field_3E4;
    u8 unknown_3E8[0x80];
    s32 field_468;
    s32 field_46C;
    s32 field_470;
    s32 field_474;
    u8 field_478;
    u8 unknown_479[0x3];
    s32 field_47C;
    float field_480;
    float field_484;
    float field_488;
    float field_48C;
    float field_490;
    u8 field_494;
    u8 unknown_495[0x3];
};
static_assert(sizeof(RocketProjectile) == 0x498);
struct EffectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Rocket {
    u8 unknown_0[0x74];
    Matrix field_74;
    u8 unknown_A0[0x28];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Object_15 field_CC;
};
static_assert(sizeof(Rocket) == 0x20B4);
struct Object_23 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_23) == 0x24);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct HitRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HitRecord) == 0x4);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Math field_1C;
    Math field_20;
    float field_24;
    Ref<Ref<Object_38>> field_28;
    u8 unknown_2C[0x4];
    Ref<Object_27> field_30;
    u8 unknown_34[0x10];
    HitRecord field_44;
    u8 unknown_48[0x4];
    float field_4C;
    float field_50;
    float field_54;
};
static_assert(sizeof(Vector3f) == 0x58);
struct Object_27 {
    u8 unknown_0[0x70];
    float field_70;
    u8 unknown_74[0x64];
    float field_D8;
    float field_DC;
    float field_E0;
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(Object_27) == 0xE8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_30 {
    u8 unknown_0[0xDE8];
    Ref<Object_31> field_DE8;
};
static_assert(sizeof(Object_30) == 0xDEC);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
    Ref<Object_32> field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct RocketClass {
    u8 unknown_0[0x50];
    float field_50;
};
static_assert(sizeof(RocketClass) == 0x54);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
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
};
static_assert(sizeof(Object_34) == 0x40);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct TurnPathPlanner {
    float field_0;
};
static_assert(sizeof(TurnPathPlanner) == 0x4);
struct Object_37 {
    u8 unknown_0[0x28];
    Ref<Party> party_28;
};
static_assert(sizeof(Object_37) == 0x2C);
struct Object_38 {
    u8 unknown_0[0x3C];
    s32 field_3C;
};
static_assert(sizeof(Object_38) == 0x40);
#pragma pack(pop)
}
