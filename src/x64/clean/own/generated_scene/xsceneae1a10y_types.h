// xsceneae1a10y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae1a10y {
#pragma pack(push, 1)
struct BushCell;
struct Object_2;
struct Object_3;
struct Vector3f;
struct Aabb;
struct DrawSection;
struct FoliageCell;
struct Camera;
struct Object_9;
struct LogicalVertex;
struct Object_11;
struct Geometry;
struct PlaneSet;
struct Object_14;
struct Transform;
struct D3D9LogicalVertexStream;
struct FoliageSystem;

struct BushCell {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    Ref<BushCell> bushCell_1C;
    Ref<BushCell> bushCell_20;
    Ref<BushCell> bushCell_24;
    Ref<BushCell> bushCell_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(BushCell) == 0x38);
struct Object_2 {
    Ref<Aabb> aabb_0;
    u32 field_4;
    u8 unknown_8[0xFC];
    Ref<Object_11> field_104;
    Ref<Geometry> geometry_108;
    s32 field_10C;
    s32 field_110;
    u8 field_114;
    u8 unknown_115[0x3];
    float field_118;
    float field_11C;
    float field_120;
    s32 field_124;
};
static_assert(sizeof(Object_2) == 0x128);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Aabb {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Aabb) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x18];
    float depthOffset;
};
static_assert(sizeof(DrawSection) == 0x38);
struct FoliageCell {
    u8 unknown_0[0x24];
    s32 field_24;
    u8 unknown_28[0x4];
    Ref<FoliageCell> foliageCell_2C;
    Ref<FoliageCell> foliageCell_30;
    Ref<FoliageCell> foliageCell_34;
    Ref<FoliageCell> foliageCell_38;
    u8 unknown_3C[0xC];
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    Ref<Object_11> field_54;
};
static_assert(sizeof(FoliageCell) == 0x58);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct LogicalVertex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalVertex) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x4C];
    s32 field_54;
};
static_assert(sizeof(Object_11) == 0x58);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct PlaneSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneSet) == 0x4);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Transform) == 0x60);
struct D3D9LogicalVertexStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(D3D9LogicalVertexStream) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
#pragma pack(pop)
}
