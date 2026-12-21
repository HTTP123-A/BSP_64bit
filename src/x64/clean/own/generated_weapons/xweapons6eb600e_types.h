// xweapons6eb600e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6eb600e {
#pragma pack(push, 1)
struct Matrix;
struct ObserverMember;
struct MCatapult;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct RefCountedPointerArray;
struct Object_10;
struct Object_11;
struct Node;
struct Object_13;
struct Model;
struct SceneNode;
struct Object_16;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct ObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverMember) == 0x4);
struct MCatapult {
    u8 unknown_0[0x30];
    Ref<Object_11> field_30;
    u8 unknown_34[0x8];
    Ref<Object_16> field_3C;
    u8 unknown_40[0x8];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x24B];
    s32 field_358;
    u8 unknown_35C[0x4];
    Ref<Object_13> field_360;
    u8 unknown_364[0x28];
    s32 field_38C;
    u8 unknown_390[0x2C];
    Ref<Node> node_3BC;
    u8 unknown_3C0[0x4];
    Ref<Node> node_3C4;
    Ref<Node> node_3C8;
    Ref<Node> node_3CC;
    u8 unknown_3D0[0x20];
    Ref<Object_7> field_3F0;
    Ref<Object_5> field_3F4;
    u8 unknown_3F8[0x1C];
    Ref<float> field_414;
    u8 unknown_418[0x30];
    s32 field_448;
    s32 field_44C;
    float field_450;
    u8 unknown_454[0x40];
    ObserverMember field_494;
    u8 unknown_498[0x14];
    float field_4AC;
    float field_4B0;
    float field_4B4;
    float field_4B8;
    float field_4BC;
    float field_4C0;
    float field_4C4;
    float field_4C8;
    float field_4CC;
    float field_4D0;
};
static_assert(sizeof(MCatapult) == 0x4D4);
struct Object_5 {
    u8 unknown_0[0x38];
    s32 field_38;
    u8 unknown_3C[0x18];
    s32 field_54;
    u8 unknown_58[0x8C];
    float field_E4;
};
static_assert(sizeof(Object_5) == 0xE8);
struct Object_6 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct Object_7 {
    u8 unknown_0[0x538];
    Ref<Object_8> field_538;
};
static_assert(sizeof(Object_7) == 0x53C);
struct Object_8 {
    u8 unknown_0[0x98];
    s32 field_98;
    u8 unknown_9C[0x2C];
    s32 field_C8;
};
static_assert(sizeof(Object_8) == 0xCC);
struct RefCountedPointerArray {
    s32 field_0;
};
static_assert(sizeof(RefCountedPointerArray) == 0x4);
struct Object_10 {
    u8 unknown_0[0x90];
    float field_90;
    float field_94;
};
static_assert(sizeof(Object_10) == 0x98);
struct Object_11 {
    u8 unknown_0[0x4A4];
    u8 movedChainMode;
    u8 unknown_4A5[0x3];
};
static_assert(sizeof(Object_11) == 0x4A8);
struct Node {
    s32 vtable;
};
static_assert(sizeof(Node) == 0x4);
struct Object_13 {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(Object_13) == 0x164);
struct Model {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Model) == 0x10);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
#pragma pack(pop)
}
