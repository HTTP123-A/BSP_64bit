// xsceneae5550y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae5550y {
#pragma pack(push, 1)
struct FoliageQuadNode;
struct Object_2;
struct Object_3;
struct ParticleManagerPointers;
struct FoliageGroups;
struct Transform;
struct FrameJobPool;
struct SceneNode;
struct Object_9;
struct Object_10;
struct GeneratedModel;
struct Object_12;
struct MeshObject;
struct Object_14;
struct Object_15;
struct Object_16;

struct FoliageQuadNode {
    float x0;
    float z0;
    float x1;
    float z1;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    u8 unknown_28[0x4];
    Ref<FoliageQuadNode> children;
    Ref<FoliageQuadNode> foliageQuadNode_30;
    Ref<FoliageQuadNode> foliageQuadNode_34;
    Ref<FoliageQuadNode> foliageQuadNode_38;
    u8 unknown_3C[0x4];
    float y0;
    float field_44;
    s32 instanceFirst;
    s32 instanceEnd;
    u8 unknown_50[0x4];
    s32 field_54;
};
static_assert(sizeof(FoliageQuadNode) == 0x58);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct ParticleManagerPointers {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ParticleManagerPointers) == 0x4);
struct FoliageGroups {
    u8 unknown_0[0x4];
    Ref<FrameJobPool> frameJobPool_4;
    s32 field_8;
    u8 unknown_C[0x4];
    ParticleManagerPointers field_10;
    u8 unknown_14[0x8];
    Ref<Transform> transform_1C;
    s32 field_20;
    Ref<GeneratedModel> generatedModel_24;
    s32 field_28;
};
static_assert(sizeof(FoliageGroups) == 0x2C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x13B];
    s32 field_198;
};
static_assert(sizeof(Transform) == 0x19C);
struct FrameJobPool {
    Ref<SceneNode> sceneNode_0;
    u32 field_4;
};
static_assert(sizeof(FrameJobPool) == 0x8);
struct SceneNode {
    u8 unknown_0[0xAC];
    float scale;
    u8 unknown_B0[0xDC];
    Ref<Object_9> field_18C;
    u8 unknown_190[0x68];
    s32 field_1F8;
};
static_assert(sizeof(SceneNode) == 0x1FC);
struct Object_9 {
    u8 unknown_0[0x70];
    u8 field_70;
    u8 unknown_71[0x9];
    u8 field_7A;
    u8 unknown_7B[0x1];
};
static_assert(sizeof(Object_9) == 0x7C);
struct Object_10 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_12 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x20];
    Ref<Object_16> field_3C;
};
static_assert(sizeof(Object_12) == 0x40);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
