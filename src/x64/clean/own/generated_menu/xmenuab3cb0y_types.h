// xmenuab3cb0y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuab3cb0y {
#pragma pack(push, 1)
struct Material;
struct GuiIcon;
struct Geometry;
struct Object_5;
struct Object_6;
struct Object_7;
struct DrawSection;
struct SizedStoragePool;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;
struct Object_16;
struct GuiText;
struct GeneratedModel;
struct Node;
struct MeshObject;
struct Object_21;
struct Object_22;

struct Material {
    u32 table;
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct GuiIcon {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    float size;
    float field_24;
    u8 unknown_28[0x24];
    Ref<GeneratedModel> sceneNode;
    u32 colour;
    u8 unknown_54[0x20];
    u8 field_74;
    u8 unknown_75[0x1F];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0x24];
    u16 currentState;
    u8 unknown_EE[0x6];
    s32 firstPair;
    u8 unknown_F8[0x8];
    u8 filterAllowed;
    u8 unknown_101[0x3];
    Material field_104;
    u8 unknown_10C[0xC];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    u8 unknown_128[0xC];
    u8 bilinearFilter;
    u8 unknown_135[0x3];
};
static_assert(sizeof(GuiIcon) == 0x138);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_13> field_8;
    s32 field_C;
    u8 unknown_10[0x24];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_7) == 0x48);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x4];
    Ref<Material> material;
};
static_assert(sizeof(DrawSection) == 0x24);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_10 {
    s32 field_0;
    u8 unknown_4[0x8];
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x10];
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_10) == 0x3C);
struct Object_11 {
    u8 unknown_0[0x2C];
    float field_2C;
    float field_30;
};
static_assert(sizeof(Object_11) == 0x34);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_13 {
    u8 items_0[1];
};
static_assert(sizeof(Object_13) == 0x1);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct GuiText {
    u8 unknown_0[0x4C];
    s32 sceneNode;
    u8 unknown_50[0x134];
    Ref<Node> node_184;
};
static_assert(sizeof(GuiText) == 0x188);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Node {
    u8 unknown_0[0x138];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
#pragma pack(pop)
}
