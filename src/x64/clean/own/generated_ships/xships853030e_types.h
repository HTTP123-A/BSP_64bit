// xships853030e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships853030e {
#pragma pack(push, 1)
struct Matrix;
struct Object_3;
struct SubmarineUnit;
struct SceneNode;
struct DrawSection;
struct MeshObject;
struct Node;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Model;
struct SubmarinePeriscopeDebris;
struct Object_21;
struct Material;
struct TaggedLeaf;
struct GameResource;
struct ScenePropertyBag;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_3 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SubmarineUnit {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x58];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x10];
    Ref<Object_15> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x8];
    u8 field_10C;
    u8 unknown_10D[0x253];
    Ref<Object_18> field_360;
    u8 unknown_364[0x140];
    Ref<Node> node_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_13> field_538;
    u8 unknown_53C[0xC4C];
    Ref<Node> node_1188;
    Ref<SceneNode> sceneNode_118C;
    s32 field_1190;
    Matrix field_1194;
    u8 unknown_1198[0x3C];
    float field_11D4;
    float field_11D8;
    float field_11DC;
    float field_11E0;
    float field_11E4;
    float field_11E8;
    u8 field_11EC;
    u8 field_11ED;
    u8 unknown_11EE[0x2];
    float field_11F0;
    float field_11F4;
    float field_11F8;
    float field_11FC;
    Object_3 field_1200;
    u8 unknown_1208[0x4];
    float field_120C;
    u8 unknown_1210[0x4];
    Ref<Node> node_1214;
    float field_1218;
    float field_121C;
    float field_1220;
    Ref<SubmarinePeriscopeDebris> submarinePeriscopeDebris_1224;
    u8 unknown_1228[0x4];
    s32 field_122C;
    float field_1230;
    u8 unknown_1234[0x4];
    s32 field_1238;
    float field_123C;
    float field_1240;
    float field_1244;
    float field_1248;
    float field_124C;
    float field_1250;
    u8 unknown_1254[0x14];
    s32 field_1268;
    u8 field_126C;
    u8 unknown_126D[0x3];
    float field_1270;
    u8 unknown_1274[0x4];
    u8 field_1278;
    u8 unknown_1279[0x3];
};
static_assert(sizeof(SubmarineUnit) == 0x127C);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
    u8 unknown_48[0xF0];
    u32 field_138;
};
static_assert(sizeof(SceneNode) == 0x13C);
struct DrawSection {
    u8 unknown_0[0x20];
    Ref<Material> material;
};
static_assert(sizeof(DrawSection) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Node {
    u8 unknown_0[0x30];
    s32 parent;
    u8 unknown_34[0x104];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct Object_9 {
    u8 unknown_0[0x34];
    float field_34;
};
static_assert(sizeof(Object_9) == 0x38);
struct Object_10 {
    u8 unknown_0[0x19F0];
    Ref<Object_11> field_19F0;
};
static_assert(sizeof(Object_10) == 0x19F4);
struct Object_11 {
    u8 unknown_0[0xA8];
    Ref<Object_12> field_A8;
};
static_assert(sizeof(Object_11) == 0xAC);
struct Object_12 {
    u8 unknown_0[0x2BC];
    Ref<TaggedLeaf> taggedLeaf_2BC;
};
static_assert(sizeof(Object_12) == 0x2C0);
struct Object_13 {
    u8 unknown_0[0x50];
    Ref<GameResource> gameResource_50;
    u8 unknown_54[0x4BC];
    float field_510;
    float field_514;
};
static_assert(sizeof(Object_13) == 0x518);
struct Object_14 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0xE0AD64];
    float field_E0AD6C;
};
static_assert(sizeof(Object_14) == 0xE0AD70);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(Object_18) == 0x164);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
struct SubmarinePeriscopeDebris {
    Ref<SubmarineUnit> submarineUnit_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(SubmarinePeriscopeDebris) == 0x10);
struct Object_21 {
    u8 unknown_0[0x48];
    Ref<Vec3> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_21) == 0x50);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct TaggedLeaf {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TaggedLeaf) == 0x4);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
