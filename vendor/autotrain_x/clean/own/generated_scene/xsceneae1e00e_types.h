// xsceneae1e00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsceneae1e00e {
#pragma pack(push, 1)
struct Shadow;
struct BushGroupType;
struct Scene;
struct GeneratedModelFinder;
struct Object_6;
struct TreeGroup;
struct TreeQuadNode;
struct Node;
struct Object_10;
struct Object_11;
struct Object_12;
struct Geometry;
struct Material;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_19;
struct Object_18;
struct TreeGroupInstance;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Transform;
struct FoliageQuadNode;
struct FoliageTypeRecord;
struct Object_31;
struct CharacterString;
struct Logic_error_std;
struct GeneratedModel;
struct Object_35;

struct Shadow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Shadow) == 0x4);
struct BushGroupType {
    s32 field_0;
    String field_4;
    String field_C;
    s32 field_14;
    s32 field_18;
    Ref<Scene> scene_1C;
    s32 field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
    u8 unknown_30[0x14];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    u32 field_54;
    u8 unknown_58[0x14];
    s32 field_6C;
};
static_assert(sizeof(BushGroupType) == 0x70);
struct Scene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Scene) == 0x4);
struct GeneratedModelFinder {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
};
static_assert(sizeof(GeneratedModelFinder) == 0xC);
struct Object_6 {
    s32 field_0;
    u8 unknown_4[0x30];
    Ref<Object_6> field_34;
    u8 unknown_38[0x4];
    Ref<Object_6> field_3C;
};
static_assert(sizeof(Object_6) == 0x40);
struct TreeGroup {
    Ref<Object_27> field_0;
    Ref<Object_10> field_4;
    s32 field_8;
    s32 field_C;
    Ref<TreeQuadNode> treeQuadNode_10;
    u8 unknown_14[0x4];
    Ref<Node> node_18;
    Ref<Object_11> field_1C;
    Ref<Object_11> field_20;
    Ref<Object_12> field_24;
    Ref<Geometry> geometry_28;
    u8 unknown_2C[0x8];
    Ref<Material> material_34;
    u8 field_38;
    u8 unknown_39[0x3];
};
static_assert(sizeof(TreeGroup) == 0x3C);
struct TreeQuadNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TreeQuadNode) == 0x4);
struct Node {
    u8 unknown_0[0x138];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct Object_10 {
    u8 unknown_0[0x8];
    Ref<GeneratedModel> generatedModel_8;
    u8 unknown_C[0x34];
    Ref<Object_26> field_40;
    s32 field_44;
};
static_assert(sizeof(Object_10) == 0x48);
struct Object_11 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_11) == 0x58);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Geometry {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(Geometry) == 0x64);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    u8 unknown_0[0x10];
    Object_16 field_10;
    u8 unknown_1C[0x8];
    s32 field_24;
    u8 unknown_28[0x4];
    Ref<Object_15> field_2C;
    Ref<Object_15> field_30;
    Ref<Object_15> field_34;
    Ref<Object_15> field_38;
};
static_assert(sizeof(Object_15) == 0x3C);
struct Object_17 {
    u8 unknown_0[0x10];
    Ref<Object_18> field_10;
};
static_assert(sizeof(Object_17) == 0x14);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_18 {
    u8 unknown_0[0x10];
    Object_19 field_10;
    u8 unknown_1C[0x8];
    s32 field_24;
    u8 unknown_28[0x4];
    Ref<Object_15> field_2C;
    Ref<Object_15> field_30;
    Ref<Object_15> field_34;
    Ref<Object_18> field_38;
};
static_assert(sizeof(Object_18) == 0x3C);
struct TreeGroupInstance {
    s32 field_0;
    Ref<Object_21> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    Ref<Scene> scene_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    Ref<Object_22> field_20;
};
static_assert(sizeof(TreeGroupInstance) == 0x24);
struct Object_21 {
    u8 unknown_0[0x8];
    Ref<GeneratedModel> generatedModel_8;
    u8 unknown_C[0x38];
    s32 field_44;
};
static_assert(sizeof(Object_21) == 0x48);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
    float field_20;
    u8 unknown_24[0x4];
    float field_28;
};
static_assert(sizeof(Object_24) == 0x2C);
struct Object_25 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_25) == 0xA8);
struct Object_26 {
    u8 unknown_0[0x10];
    s32 field_10;
    u8 unknown_14[0x20];
    u16 field_34;
    u8 unknown_36[0x2];
};
static_assert(sizeof(Object_26) == 0x38);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    u8 unknown_124[0x4];
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct FoliageQuadNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageQuadNode) == 0x4);
struct FoliageTypeRecord {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    Ref<Scene> scene_8;
    String field_C;
    String field_14;
    String field_1C;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(FoliageTypeRecord) == 0x30);
struct Object_31 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    Ref<Scene> scene_8;
    String field_C;
    String field_14;
    String field_1C;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_31) == 0x30);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct GeneratedModel {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(GeneratedModel) == 0x8);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
#pragma pack(pop)
}
