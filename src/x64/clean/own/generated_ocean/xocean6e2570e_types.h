// xocean6e2570e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean6e2570e {
#pragma pack(push, 1)
struct ProjectileTickableEntity;
struct PointEffect;
struct EffectHandle;
struct WaterMineClass;
struct Object_5;
struct Vector3f;
struct DepthChargeProjectile;
struct Object_8;
struct Object_9;
struct Object_10;
struct Matrix;
struct EntityPose;
struct Object_13;
struct Object_14;
struct GameWorld;
struct LeakManager;
struct Object_17;
struct Object_18;
struct Object_19;
struct Vector3;
struct OceanWaveField;
struct Object_23;
struct PlaneFlight;
struct Plane;
struct Object_25;
struct Object_27;
struct MissionScoring;

struct ProjectileTickableEntity {
    u8 unknown_0[0x24];
    Ref<EffectHandle> effectHandle_24;
    Ref<PointEffect> pointEffect_28;
    u8 unknown_2C[0x18];
    u8 field_44;
    u8 unknown_45[0x3];
};
static_assert(sizeof(ProjectileTickableEntity) == 0x48);
struct PointEffect {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x4C];
    float field_54;
};
static_assert(sizeof(PointEffect) == 0x58);
struct EffectHandle {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EffectHandle) == 0x4);
struct WaterMineClass {
    s32 v0RandomFactorD8;
    u8 unknown_4[0x4];
    s32 hasWaterSplashEfxE0;
    u8 unknown_C[0xC8];
    s32 field_D4;
    u8 unknown_D8[0x8];
    Ref<Object_5> field_E0;
};
static_assert(sizeof(WaterMineClass) == 0xE4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct DepthChargeProjectile {
    u8 unknown_0[0x30];
    Ref<Object_9> field_30;
    u8 unknown_34[0x94];
    u8 field_C8;
    u8 unknown_C9[0x33];
    Vector3f field_FC;
    u8 unknown_108[0x4];
    u8 field_10C;
    u8 unknown_10D[0x207];
    Ref<Object_14> field_314;
    float field_318;
    float field_31C;
    float field_320;
    u8 unknown_324[0x4C];
    s32 field_370;
    s32 field_374;
    s32 field_378;
    u8 unknown_37C[0x5C];
    s32 field_3D8;
    u8 unknown_3DC[0x8C];
    float field_468;
    u8 unknown_46C[0x4];
    float field_470;
};
static_assert(sizeof(DepthChargeProjectile) == 0x474);
struct Object_8 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_8) == 0x21A4);
struct Object_9 {
    u8 unknown_0[0x7C];
    Ref<Object_10> field_7C;
};
static_assert(sizeof(Object_9) == 0x80);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x424];
    Ref<Object_13> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_13 {
    u8 unknown_0[0xA0];
    float field_A0;
    float field_A4;
    float field_A8;
};
static_assert(sizeof(Object_13) == 0xAC);
struct Object_14 {
    u8 unknown_0[0x70];
    u32 field_70;
    u8 unknown_74[0x40];
    s32 field_B4;
    s32 field_B8;
};
static_assert(sizeof(Object_14) == 0xBC);
struct GameWorld {
    u8 unknown_0[0xA8];
    Ref<OceanWaveField> oceanWaveField_A8;
};
static_assert(sizeof(GameWorld) == 0xAC);
struct LeakManager {
    u8 unknown_0[0x14];
    s32 field_14;
    u8 unknown_18[0x4];
    Ref<float> field_1C;
};
static_assert(sizeof(LeakManager) == 0x20);
struct Object_17 {
    float items_0[6];
};
static_assert(sizeof(Object_17) == 0x18);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct OceanWaveField {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanWaveField) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
    Ref<Object_25> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct PlaneFlight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlight) == 0x4);
struct Plane {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    Matrix axisX;
    u8 unknown_D0[0x10];
    float field_E0;
    u8 unknown_E4[0x18];
    Vec3 worldPosition;
    u8 unknown_108[0xA8];
    s32 leadingParty;
    u8 unknown_1B4[0x384];
    Ref<Object_27> field_538;
    u8 unknown_53C[0x3C4];
    s32 field_900;
    u8 unknown_904[0xEC];
    float field_9F0;
    u8 unknown_9F4[0x48];
    Object_23 field_A3C;
    u8 unknown_A48[0x5C];
    Ref<PointEffect> pointEffect_AA4;
    u8 unknown_AA8[0x8];
    PlaneFlight field_AB0;
    u8 unknown_AB4[0x180];
    u8 field_C34;
    u8 unknown_C35[0x3];
};
static_assert(sizeof(Plane) == 0xC38);
struct Object_25 {
    Ref<PointEffect> pointEffect_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_27 {
    u8 unknown_0[0x198];
    float field_198;
};
static_assert(sizeof(Object_27) == 0x19C);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
#pragma pack(pop)
}
