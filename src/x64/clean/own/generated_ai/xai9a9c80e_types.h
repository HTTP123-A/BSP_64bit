// xai9a9c80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a9c80e {
#pragma pack(push, 1)
struct BotApproach;
struct BotApproachDogfight;
struct Object_4;
struct BotTaskDogfight;
struct Matrix;
struct EntityPose;
struct Object_7;
struct WeaponDirector;
struct CommandTarget;
struct Object_10;
struct Object_11;
struct ArchiveWriterRef;
struct Object_13;
struct Vector3f;
struct Vector3;
struct Object_16;
struct Math;
struct Object_18;
struct Unit;
struct Object_20;
struct PlaneClass;
struct Object_22;
struct Object_23;
struct BotStateRegistry;
struct Object_25;
struct Game;

struct BotApproach {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproach) == 0x4);
struct BotApproachDogfight {
    s32 field_0;
    Ref<Unit> unit_4;
    Ref<PlaneClass> planeClass_8;
    Ref<Object_7> field_C;
    u8 unknown_10[0x4];
    Ref<Object_20> field_14;
    u8 unknown_18[0x9C];
    Ref<EntityPose> entityPose_B4;
    u8 unknown_B8[0x14];
    Ref<EntityPose> entityPose_CC;
    u8 field_D0;
    u8 unknown_D1[0xB];
    float field_DC;
    float field_E0;
    u8 unknown_E4[0x34];
    BotApproach field_118;
};
static_assert(sizeof(BotApproachDogfight) == 0x11C);
struct Object_4 {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0x18];
    float field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct BotTaskDogfight {
    s32 field_0;
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Object_10> field_C;
    u8 unknown_10[0x4];
    Ref<Object_16> field_14;
    u8 unknown_18[0x9C];
    Ref<EntityPose> entityPose_B4;
    u8 unknown_B8[0x14];
    Ref<Object_10> field_CC;
    u8 unknown_D0[0x14];
    float field_E4;
    u8 unknown_E8[0x224];
    u32 field_30C;
    Ref<Object_4> field_310;
    u8 unknown_314[0x30];
    float field_344;
    u8 unknown_348[0x15];
    u8 field_35D;
    u8 unknown_35E[0x9A];
    BotApproachDogfight field_3F8;
    u8 unknown_514[0xD0];
    Object_4 field_5E4;
    u8 unknown_61C[0x88];
    Object_4 field_6A4;
    u8 unknown_6DC[0x4];
    u8 field_6E0;
    u8 unknown_6E1[0x3];
    Object_4 field_6E4;
};
static_assert(sizeof(BotTaskDogfight) == 0x71C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x67];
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
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_7 {
    u8 unknown_0[0x370];
    s32 field_370;
};
static_assert(sizeof(Object_7) == 0x374);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Object_10 {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
    Ref<EntityPose> entityPose_3D0;
};
static_assert(sizeof(Object_10) == 0x3D4);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_11) == 0x10);
struct ArchiveWriterRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveWriterRef) == 0x4);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_16 {
    u8 unknown_0[0x230];
    float field_230;
};
static_assert(sizeof(Object_16) == 0x234);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_18 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    float field_100;
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
struct Object_20 {
    u8 unknown_0[0x20C];
    s32 field_20C;
    u8 unknown_210[0x10];
    s32 field_220;
};
static_assert(sizeof(Object_20) == 0x224);
struct PlaneClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneClass) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(Object_22) == 0x1C);
struct Object_23 {
    u8 field_0;
};
static_assert(sizeof(Object_23) == 0x1);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct Object_25 {
    u8 unknown_0[0x9D4];
    s32 field_9D4;
};
static_assert(sizeof(Object_25) == 0x9D8);
struct Game {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Game) == 0x4);
#pragma pack(pop)
}
