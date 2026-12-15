// xscene7ada60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene7ada60e {
#pragma pack(push, 1)
struct OwnedPointsPathSource;
struct Vector3;
struct RefHolderDB04;
struct Object_4;
struct EntityCommand;
struct Object_6;
struct Point3PtrArray;
struct Vector3f;
struct Geometry;
struct Object_10;
struct Object_11;
struct Vector4f;
struct Path;
struct Object_14;
struct ScenePath;
struct Matrix;
struct EntityPose;
struct Object_18;

struct OwnedPointsPathSource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OwnedPointsPathSource) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct RefHolderDB04 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(RefHolderDB04) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct EntityCommand {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(EntityCommand) == 0x14);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Point3PtrArray {
    u8 unknown_0[0x8];
    Ref<Object_11> field_8;
};
static_assert(sizeof(Point3PtrArray) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Geometry {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Geometry) == 0x18);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Object_11 {
    Ref<Vec3> items_0[1];
};
static_assert(sizeof(Object_11) == 0x4);
struct Vector4f {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Vector4f) == 0x20);
struct Path {
    u8 unknown_0[0x1E4];
    Point3PtrArray field_1E4;
};
static_assert(sizeof(Path) == 0x1F0);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct ScenePath {
    u8 unknown_0[0x8];
    Ref<Ref<Vec3>> slots;
    u8 unknown_C[0x8];
    Ref<EntityPose> entityPose_14;
};
static_assert(sizeof(ScenePath) == 0x18);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_D0[0x3C];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_18) == 0x10);
#pragma pack(pop)
}
