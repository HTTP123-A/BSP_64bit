// xoceanba44f0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xoceanba44f0y {
#pragma pack(push, 1)
struct OceanWaterParticles;
struct Object_3;
struct Material;
struct Object_5;
struct Object_6;
struct DrawSection;
struct GeneratedModel;
struct Node;
struct Object_10;
struct Object_16;
struct Object_15;
struct Object_14;
struct Object_13;
struct Object_12;
struct Object_11;
struct MeshObject;
struct Geometry;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct OceanWaveField;
struct Object_25;
struct Object_26;
struct OceanHeightGenerator;
struct Object_28;

struct OceanWaterParticles {
    u8 unknown_0[0xC];
    Ref<Object_10> field_C;
    Ref<Node> node_10;
    Ref<DrawSection> drawSection_14;
    Ref<Object_6> field_18;
    s32 field_1C;
    u32 field_20;
    u8 unknown_24[0x4];
    u32 field_28;
    u8 unknown_2C[0x4];
    u32 volumeSize70;
    u8 unknown_34[0x90];
    s32 field_C4;
    s32 field_C8;
    u32 field_CC;
    u8 unknown_D0[0xC];
    u32 field_DC;
    u8 unknown_E0[0xC];
    u32 field_EC;
    u8 unknown_F0[0xC];
    u32 field_FC;
    u8 unknown_100[0xC];
    u32 field_10C;
};
static_assert(sizeof(OceanWaterParticles) == 0x110);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC4];
    s32 field_CC;
};
static_assert(sizeof(Object_5) == 0xD0);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x24];
    s32 field_34;
    Ref<Object_20> field_38;
    Ref<Object_21> field_3C;
    Ref<Object_22> field_40;
    Ref<Object_23> field_44;
};
static_assert(sizeof(Object_6) == 0x48);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<Object_10> field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_16 {
    u16 field_0;
};
static_assert(sizeof(Object_16) == 0x2);
struct Object_15 {
    u16 field_0;
    Object_16 field_2;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u16 field_0;
    Object_15 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    u16 field_0;
    u8 items_2[6];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_12 {
    u16 field_0;
    Object_13 field_2;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_11 {
    u16 field_0;
    u8 items_2[10];
};
static_assert(sizeof(Object_11) == 0xC);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct OceanWaveField {
    u8 unknown_0[0xFC];
    u32 field_FC;
    u32 field_100;
    u8 unknown_104[0x18];
    Ref<GeneratedModel> generatedModel_11C;
    u8 unknown_120[0x4];
    Ref<Object_6> field_124;
    s32 field_128;
    Ref<Material> material_12C;
    u8 unknown_130[0x18C];
    Ref<OceanHeightGenerator> oceanHeightGenerator_2BC;
};
static_assert(sizeof(OceanWaveField) == 0x2C0);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct OceanHeightGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OceanHeightGenerator) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
