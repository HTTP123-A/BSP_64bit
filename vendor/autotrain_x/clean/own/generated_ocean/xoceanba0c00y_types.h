// xoceanba0c00y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanba0c00y {
#pragma pack(push, 1)
struct OceanPairVector;
struct OceanCoverageRegionVector;
struct OceanWaveField;
struct Transform;
struct GeneratedModel;
struct Object_6;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct OceanByteVector;
struct Object_12;
struct Object_15;
struct Object_14;
struct Object_17;
struct Object_16;
struct DrawSection;
struct LogicalVertexStream;
struct Object_20;
struct SizedStoragePool;
struct MeshObject;
struct Object_23;
struct Object_24;
struct OceanBeams;
struct Object_26;
struct Material;
struct Object_28;
struct Object_29;
struct Object_30;
struct Node;
struct Object_32;
struct Object_38;
struct Object_37;
struct Object_36;
struct Object_35;
struct Object_34;
struct Object_33;
struct Geometry;
struct Object_40;
struct TaggedLeaf;
struct Effect;
struct Object_43;

struct OceanPairVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(OceanPairVector) == 0x8);
struct OceanCoverageRegionVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(OceanCoverageRegionVector) == 0x8);
struct OceanWaveField {
    u8 unknown_0[0x2BC];
    Ref<TaggedLeaf> taggedLeaf_2BC;
    u8 unknown_2C0[0x354];
    OceanPairVector field_614;
    s32 field_61C;
    OceanCoverageRegionVector regions;
    s32 field_628;
};
static_assert(sizeof(OceanWaveField) == 0x62C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    u8 unknown_124[0x4];
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct GeneratedModel {
    Ref<Object_10> vtable;
    u8 unknown_4[0x30];
    Ref<GeneratedModel> firstChild;
    u8 unknown_38[0x4];
    Ref<GeneratedModel> nextSibling;
};
static_assert(sizeof(GeneratedModel) == 0x40);
struct Object_6 {
    Ref<Object_16> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    Ref<Transform> transform_0;
    Ref<Object_14> field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    String field_C;
    Ref<OceanCoverageRegionVector> oceanCoverageRegionVector_14;
    Ref<Object_12> field_18;
    u8 unknown_1C[0x8];
    float field_24;
    u8 unknown_28[0x8];
    float field_30;
    float field_34;
    u8 unknown_38[0x8];
    float field_40;
};
static_assert(sizeof(Object_9) == 0x44);
struct Object_10 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    Ref<Object_23> field_20;
};
static_assert(sizeof(Object_11) == 0x24);
struct OceanByteVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(OceanByteVector) == 0xC);
struct Object_12 {
    Ref<Transform> transform_0;
    OceanByteVector field_4;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_12) == 0x30);
struct Object_15 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_14 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_17 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_16 {
    u8 items_0[4];
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x4];
    Ref<Object_20> material;
    u8 unknown_24[0x18];
    Ref<LogicalVertexStream> firstStream;
};
static_assert(sizeof(DrawSection) == 0x40);
struct LogicalVertexStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LogicalVertexStream) == 0x4);
struct Object_20 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Object_20) == 0x38);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_23 {
    u8 unknown_0[0x7C];
    Ref<Effect> effect_7C;
};
static_assert(sizeof(Object_23) == 0x80);
struct Object_24 {
    Ref<Transform> transform_0;
    Ref<GeneratedModel> generatedModel_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct OceanBeams {
    u8 unknown_0[0xC];
    Ref<Object_32> field_C;
    u8 unknown_10[0x4];
    Ref<Node> node_14;
    Ref<Geometry> geometry_18;
    Ref<DrawSection> drawSection_1C;
    Ref<Object_30> field_20;
    Ref<Object_29> field_24;
    s32 field_28;
    u32 field_2C;
    u8 unknown_30[0x4];
    u32 field_34;
    u8 unknown_38[0x18];
    float field_50;
    u8 unknown_54[0x28];
    float field_7C;
    float field_80;
    u8 unknown_84[0x48];
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    u32 field_DC;
    u32 field_E0;
    Ref<Object_40> field_E4;
    Ref<s32> field_E8;
    float field_EC;
    float field_F0;
    s32 field_F4;
    s32 field_F8;
};
static_assert(sizeof(OceanBeams) == 0xFC);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Node {
    u8 unknown_0[0x138];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct Object_32 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_32) == 0xC);
struct Object_38 {
    u16 field_0;
};
static_assert(sizeof(Object_38) == 0x2);
struct Object_37 {
    u16 field_0;
    Object_38 field_2;
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_36 {
    u16 field_0;
    Object_37 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_35 {
    u16 field_0;
    u8 items_2[6];
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_34 {
    u16 field_0;
    Object_35 field_2;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_33 {
    u16 field_0;
    u8 items_2[10];
};
static_assert(sizeof(Object_33) == 0xC);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct TaggedLeaf {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TaggedLeaf) == 0x4);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
#pragma pack(pop)
}
