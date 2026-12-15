// xeffects49b1f0_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects49b1f0_lc1g {
#pragma pack(push, 1)
struct WeightedIndex;
struct Object_3;
struct PlaneDebrisSpawner;
struct Object_4;
struct Object_5;
struct PointEffect;
struct Vector3f;
struct Matrix;
struct SurfaceProbe;
struct Object_11;
struct EntityPose;
struct Object_12;
struct Object_13;
struct Object_14;
struct RetainedReference;
struct MissionEntity;
struct Object_17;
struct Object_18;
struct Vector3;
struct Object_20;
struct World;
struct GameWorld;

struct WeightedIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeightedIndex) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct PlaneDebrisSpawner {
    u8 unknown_0[0xD];
    WeightedIndex field_D;
    u8 unknown_11[0xF];
    Object_3 field_20;
    u8 unknown_2C[0x18];
    Ref<EntityPose> entityPose_44;
    u8 field_48;
    u8 field_49;
    u8 unknown_4A[0x2];
    float field_4C;
};
static_assert(sizeof(PlaneDebrisSpawner) == 0x50);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
};
static_assert(sizeof(Object_4) == 0x44);
struct Object_5 {
    Ref<SurfaceProbe> surfaceProbe_0;
    Ref<SurfaceProbe> surfaceProbe_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct PointEffect {
    float field_0;
    u8 unknown_4[0x3];
    u8 field_7;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(PointEffect) == 0x14);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x3];
    u8 field_F;
    Ref<PlaneDebrisSpawner> planeDebrisSpawner_10;
};
static_assert(sizeof(Vector3f) == 0x14);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SurfaceProbe {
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
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    u32 field_58;
    u8 unknown_5C[0x3C];
    Matrix field_98;
};
static_assert(sizeof(SurfaceProbe) == 0x9C);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_11) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_11 world;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_12 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
};
static_assert(sizeof(Object_12) == 0x58);
struct Object_13 {
    s32 field_0;
    Ref<Object_12> field_4;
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
    float field_40;
    float field_44;
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
};
static_assert(sizeof(Object_13) == 0x54);
struct Object_14 {
    Ref<MissionEntity> missionEntity_0;
    Ref<Object_17> field_4;
    SurfaceProbe field_8;
};
static_assert(sizeof(Object_14) == 0xA4);
struct RetainedReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(RetainedReference) == 0x4);
struct MissionEntity {
    u8 unknown_0[0x74];
    Matrix field_74;
    u8 unknown_78[0x110];
    RetainedReference field_188;
    float field_18C;
};
static_assert(sizeof(MissionEntity) == 0x190);
struct Object_17 {
    u8 unknown_0[0x58];
    float field_58;
    Ref<SurfaceProbe> surfaceProbe_5C;
    Ref<SurfaceProbe> surfaceProbe_60;
};
static_assert(sizeof(Object_17) == 0x64);
struct Object_18 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_18) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_20 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
    u8 unknown_19D0[0x1C];
    s32 field_19EC;
    Ref<GameWorld> gameWorld_19F0;
};
static_assert(sizeof(Object_20) == 0x19F4);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
#pragma pack(pop)
}
