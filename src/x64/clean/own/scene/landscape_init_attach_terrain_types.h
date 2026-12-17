#pragma once
#include "../auto/auto_support.h"

namespace game::scene_landscape_init_attach_terrain {
#pragma pack(push, 1)
struct SpatialNode;
struct Matrix;
struct Landscape;
struct Object_6;
struct SceneProperty;
struct Object_8;
struct Object_9;
struct SpatialIndex;
struct Object_11;
struct Object_12;
struct DecalList;

struct Box {
    Vec3 low;
    Vec3 high;
};
struct Vec2 {
    float x, y;
};
struct SpatialNode {
    u8 unknown_0[0x4C];
    Ref<Landscape> owner;
    u8 unknown_50[0x80];
    Ref<Matrix> matrices[10];
    s32 matrixCount;
};
static_assert(sizeof(SpatialNode) == 0xFC);
struct Matrix {
    float m[4][4];
};
struct Landscape {
    u8 unknown_0[0x58];
    s32 worldMatrixCc;
    u8 unknown_5C[0x64];
    Ref<Object_6> definition;
    u8 unknown_C4[0x4];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    Matrix pose;
    u8 unknown_10C[0x5C];
    s32 field_168;
    u8 unknown_16C[0x78];
    SpatialNode field_1E4;
    u8 unknown_2E0[0x64];
    Matrix field_344;
    Matrix field_384;
    String field_3C4;
    s32 field_3CC;
    Ref<Object_11> field_3D0;
    s32 field_3D4;
    s32 field_3D8;
    float field_3DC;
    u8 unknown_3E0[0x38];
    s32 field_418;
    s32 field_41C;
    s32 field_420;
    String field_424;
    s32 field_42C;
};
static_assert(sizeof(Landscape) == 0x430);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 kind;
    s32 properties;
};
static_assert(sizeof(Object_6) == 0xC);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    float x;                                                              // a single number stands here as well, as s32 when the type is 0
    float y;
    float z;
};
static_assert(sizeof(SceneProperty) == 0x18);
struct Object_8 {
    u8 unknown_0[0x19F0];
    Ref<Object_9> field_19F0;
};
static_assert(sizeof(Object_8) == 0x19F4);
struct Object_9 {
    u8 unknown_0[0xA8];
    Ref<Object_12> field_A8;
};
static_assert(sizeof(Object_9) == 0xAC);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct DecalList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DecalList) == 0x4);
#pragma pack(pop)
}
