// xcamera_and_input42c560_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input42c560 {
#pragma pack(push, 1)
struct CameraMover;
struct AnimEntity;
struct Object_4;
struct Object_5;
struct Object_6;
struct Node;
struct Game;
struct LargeReconPlaneUnitInstance;
struct Matrix;
struct Object_12;
struct TorpedoViewCamera;
struct Observer;
struct Transform;
struct StationaryProp;
struct SceneNode;
struct Object_17;
struct PointerVector;
struct BombViewCamera;

struct CameraMover {
    u8 unknown_0[0x1BC];
    s32 camera;
    u8 unknown_1C0[0xF8];
    u32 field_2B8;
    u8 unknown_2BC[0x7C];
    Ref<Node> node_338;
};
static_assert(sizeof(CameraMover) == 0x33C);
struct AnimEntity {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x50];
    Ref<char> field_158;
    String field_15C;
};
static_assert(sizeof(AnimEntity) == 0x164);
struct Object_4 {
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
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct Object_5 {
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
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_5) == 0x40);
struct Object_6 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_6) == 0x10);
struct Node {
    u8 unknown_0[0x4];
    s32 users;
};
static_assert(sizeof(Node) == 0x8);
struct Game {
    u8 unknown_0[0x19EC];
    s32 effects;
    u8 unknown_19F0[0xC];
    Ref<Transform> camera;
    u8 unknown_1A00[0x4D4];
    Ref<CameraMover> cameraMover_1ED4;
};
static_assert(sizeof(Game) == 0x1ED8);
struct LargeReconPlaneUnitInstance {
    u8 unknown_0[0x158];
    s32 field_158;
};
static_assert(sizeof(LargeReconPlaneUnitInstance) == 0x15C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct TorpedoViewCamera {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x4C];
    Matrix field_74;
    u8 unknown_78[0xC];
    float field_84;
    float field_88;
    float field_8C;
    u8 unknown_90[0x4];
    float field_94;
    float field_98;
    float field_9C;
    u8 unknown_A0[0x4];
    float field_A4;
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x14];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    s32 field_170;
    u8 unknown_174[0x210];
    Object_12 field_384;
    float field_39C;
    float field_3A0;
    float field_3A4;
    float field_3A8;
    float field_3AC;
    float field_3B0;
    float field_3B4;
    float field_3B8;
    float field_3BC;
    float field_3C0;
    float field_3C4;
    float field_3C8;
};
static_assert(sizeof(TorpedoViewCamera) == 0x3CC);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct StationaryProp {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(StationaryProp) == 0x110);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct PointerVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PointerVector) == 0x4);
struct BombViewCamera {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(BombViewCamera) == 0xC8);
#pragma pack(pop)
}
