// xscene98a500e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene98a500e {
#pragma pack(push, 1)
struct Object_2;
struct SpatialIndex;
struct Matrix;
struct SpatialNode;
struct Vector3f;
struct Object_6;
struct HitRecord;
struct Geometry;
struct Object_8;
struct Object_10;
struct Object_11;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct StdBasicStreambuf;
struct Object_18;

struct Object_2 {
    Ref<Object_10> field_0;
    u32 field_4;
    u8 unknown_8[0x250];
    u32 field_258;
};
static_assert(sizeof(Object_2) == 0x25C);
struct SpatialIndex {
    s32 vtable;
    s32 field_4;
    Ref<SpatialNode> loose[31];
    u8 cellHead[4];
    u8 unknown_88[0x15F8C];
    Ref<SpatialNode> rootListHead;
};
static_assert(sizeof(SpatialIndex) == 0x16018);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SpatialNode {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x37];
    s32 field_40;
    Ref<SpatialNode> spatialNode_44;
    Ref<SpatialNode> spatialNode_48;
    Ref<EntityPose> entityPose_4C;
    Matrix field_50;
    u8 unknown_54[0x3C];
    Matrix field_90;
    u8 unknown_94[0x68];
    Ref<Ref<SpatialNode>> field_FC;
    s32 field_100;
    s32 field_104;
    Ref<SpatialNode> spatialNode_108;
    Vec3 field_10C;
    Vec3 field_118;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    float field_138;
    float field_13C;
    u8 unknown_140[0x8];
    float field_148;
    u8 unknown_14C[0xC];
    u8 field_158;
    u8 unknown_159[0x3];
    s32 field_15C;
};
static_assert(sizeof(SpatialNode) == 0x160);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_6 {
    u8 unknown_0[0x4C];
    Ref<Object_18> field_4C;
    u8 unknown_50[0xEC];
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
    float field_150;
};
static_assert(sizeof(Object_6) == 0x154);
struct HitRecord {
    u8 unknown_0[0x8];
    float place;
    float ignoreFalloff;
    float armourSelector;
};
static_assert(sizeof(HitRecord) == 0x14);
struct Geometry {
    float field_0;
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    Geometry field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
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
struct Object_13 {
    u8 unknown_0[0x20];
    Ref<s32> field_20;
    u8 unknown_24[0xC];
    Ref<s32> field_30;
};
static_assert(sizeof(Object_13) == 0x34);
struct Object_14 {
    u8 unknown_0[0x38];
    Ref<Ref<Object_15>> field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    Ref<s32> field_10;
    Ref<s32> field_14;
    s32 field_18;
    s32 field_1C;
    Ref<s32> field_20;
    Ref<s32> field_24;
    s32 field_28;
    s32 field_2C;
    Ref<s32> field_30;
    Ref<s32> field_34;
};
static_assert(sizeof(Object_16) == 0x38);
struct StdBasicStreambuf {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StdBasicStreambuf) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
#pragma pack(pop)
}
