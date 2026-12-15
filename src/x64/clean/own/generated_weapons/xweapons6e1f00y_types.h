// xweapons6e1f00y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons6e1f00y {
#pragma pack(push, 1)
struct DepthChargeProjectile;
struct EntityPose;
struct Matrix;
struct Object_4;
struct SceneNode;
struct Object_6;
struct Object_7;
struct Object_8;
struct ProjectileTickableEntity;
struct Object_10;
struct Object_11;
struct Projectile;
struct Node;
struct GameWorld;

struct DepthChargeProjectile {
    u32 table;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x24];
    float field_38;
    float field_3C;
    float field_40;
    u8 field_44;
    u8 unknown_45[0x8F];
    Ref<Object_8> field_D4;
    u8 unknown_D8[0x70];
    u8 field_148;
    u8 unknown_149[0xB];
    Ref<Object_4> field_154;
};
static_assert(sizeof(DepthChargeProjectile) == 0x158);
struct EntityPose {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x10];
    u8 field_5C;
    u8 unknown_5D[0x6B];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    s32 field_FC;
    s32 field_100;
    s32 field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(EntityPose) == 0x110);
struct Matrix {
    float row;
    float field_4;
    float field_8;
};
static_assert(sizeof(Matrix) == 0xC);
struct Object_4 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_6 {
    u8 unknown_0[0x19F0];
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct Object_7 {
    u8 unknown_0[0x24];
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_7) == 0x2C);
struct Object_8 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct ProjectileTickableEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ProjectileTickableEntity) == 0x4);
struct Object_10 {
    u8 unknown_0[0x2C];
    s32 field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_11 {
    u8 unknown_0[0x11C];
    s32 field_11C;
    s32 field_120;
};
static_assert(sizeof(Object_11) == 0x124);
struct Projectile {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Projectile) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
#pragma pack(pop)
}
