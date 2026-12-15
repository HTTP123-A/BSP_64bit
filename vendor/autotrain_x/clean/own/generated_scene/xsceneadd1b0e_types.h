// xsceneadd1b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneadd1b0e {
#pragma pack(push, 1)
struct TerrainGrid;
struct Object_4;
struct Object_5;
struct TerrainQuadtree;
struct TerrainHeightField;
struct TerrainTile;
struct Object_8;
struct Object_9;
struct StructuredNode;
struct StructuredReader;
struct Stream;
struct Object_13;
struct Object_14;
struct Transform;
struct TerrainBlockU16;
struct StreamWriter;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Node;
struct SizedStoragePool;
struct Object_25;
struct TerrainBlockU8;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Aabb;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct FoliageEntryNode;
struct Object_37;
struct BushGroupModel;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;

struct TerrainGrid {
    s32 origin;
    s32 cell;
    Ref<Ref<TerrainTile>> heightScale;
};
static_assert(sizeof(TerrainGrid) == 0xC);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct TerrainQuadtree {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TerrainQuadtree) == 0x4);
struct TerrainHeightField {
    u32 table;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    float field_14;
    float field_18;
    Ref<Object_39> field_1C;
    String field_20;
    s32 field_28;
    Ref<Transform> transform_2C;
    s32 field_30;
    s32 field_34;
    TerrainGrid field_38;
    Object_4 field_44;
    u8 field_50;
    u8 field_51;
    u8 unknown_52[0x2];
    String field_54;
    s32 field_5C;
    s32 field_60;
    Ref<Object_21> field_64;
    Object_5 field_68;
    float field_80;
    float field_84;
    TerrainQuadtree field_88;
};
static_assert(sizeof(TerrainHeightField) == 0x8C);
struct TerrainTile {
    u8 unknown_0[0x8];
    Ref<Object_32> field_8;
    u8 unknown_C[0x8];
    float field_14;
    float field_18;
    float field_1C;
    u8 unknown_20[0x4];
    Ref<Transform> transform_24;
};
static_assert(sizeof(TerrainTile) == 0x28);
struct Object_8 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct StructuredNode {
    s32 streams;
    float strings;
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
};
static_assert(sizeof(StructuredNode) == 0x34);
struct StructuredReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StructuredReader) == 0x4);
struct Stream {
    u8 unknown_0[0x4];
    u32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x14];
    s32 field_14;
    u8 unknown_18[0x8];
    s32 field_20;
};
static_assert(sizeof(Object_14) == 0x24);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    float world;
    u8 unknown_F4[0x10];
    float field_104;
    u8 unknown_108[0x10];
    float field_118;
};
static_assert(sizeof(Transform) == 0x11C);
struct TerrainBlockU16 {
    u8 unknown_0[0x2C];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    s32 field_3C;
    Ref<u16> field_40;
};
static_assert(sizeof(TerrainBlockU16) == 0x44);
struct StreamWriter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StreamWriter) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    String field_4;
    String field_C;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    u8 field_0;
};
static_assert(sizeof(Object_19) == 0x1);
struct Object_20 {
    u8 field_0;
};
static_assert(sizeof(Object_20) == 0x1);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_25 {
    Ref<Object_26> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct TerrainBlockU8 {
    s32 field_0;
    u8 unknown_4[0x18];
    Ref<Object_27> field_1C;
    Ref<Object_28> field_20;
    Ref<Node> node_24;
    Object_25 field_28;
    u8 unknown_30[0x8];
    Object_25 field_38;
};
static_assert(sizeof(TerrainBlockU8) == 0x40);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Aabb {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Aabb) == 0x4);
struct Object_31 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_31) == 0x18);
struct Object_32 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_32) == 0x1C);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct Object_34 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_34) == 0x10);
struct Object_35 {
    u8 unknown_0[0x4];
    String field_4;
    String field_C;
};
static_assert(sizeof(Object_35) == 0x14);
struct FoliageEntryNode {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(FoliageEntryNode) == 0x18);
struct Object_37 {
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
};
static_assert(sizeof(Object_37) == 0x28);
struct BushGroupModel {
    s32 field_0;
};
static_assert(sizeof(BushGroupModel) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
#pragma pack(pop)
}
