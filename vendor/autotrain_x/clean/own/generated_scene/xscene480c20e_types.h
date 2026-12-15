// xscene480c20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene480c20e {
#pragma pack(push, 1)
struct SceneEntity;
struct Game;
struct Object_4;
struct EntityViewCheck;
struct EntityPose;
struct Object_6;
struct Object_8;
struct SceneEntityLayer;
struct MissionEntity;
struct Box;
struct Object_11;
struct ObserverLink;
struct UnitList;
struct Object_14;
struct Object_15;
struct Object_16;
struct SoldierGlobals;
struct SceneNode;
struct Object_19;
struct Object_20;
struct AnimClass;
struct UnitPartInstance;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Node;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;

struct SceneEntity {
    u8 unknown_0[0xDC];
    Ref<Object_30> field_DC;
};
static_assert(sizeof(SceneEntity) == 0xE0);
struct Game {
    u8 unknown_0[0x19EC];
    s32 effects;
    u8 unknown_19F0[0x5F4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct EntityViewCheck {
    u8 unknown_0[0x14C];
    Ref<EntityPose> entityPose_14C;
    u8 unknown_150[0x30];
    u8 field_180;
    u8 unknown_181[0x1B];
    Object_4 field_19C;
};
static_assert(sizeof(EntityViewCheck) == 0x1B4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x430];
    Ref<Object_6> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_6 {
    u8 unknown_0[0xA0];
    float field_A0;
    float field_A4;
    u8 unknown_A8[0x4];
    float field_AC;
};
static_assert(sizeof(Object_6) == 0xB0);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Ref<MissionEntity>> field_4;
    s32 field_8;
    u8 unknown_C[0x4];
};
static_assert(sizeof(Object_8) == 0x10);
struct SceneEntityLayer {
    u8 unknown_0[0x18C];
    Object_8 items_18C[1];
};
static_assert(sizeof(SceneEntityLayer) == 0x19C);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Box {
    float lo;
    float field_4;
    float most;
    float hi;
    float field_10;
    float field_14;
    float ok;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
};
static_assert(sizeof(Box) == 0x70);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct UnitList {
    s32 count;
    Ref<Object_14> last;
    Ref<Object_15> first;
};
static_assert(sizeof(UnitList) == 0xC);
struct Object_14 {
    Ref<Object_15> field_0;
    Ref<Object_14> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct SoldierGlobals {
    s32 shadowClipDistance;
    u8 unknown_4[0x18];
    u8 field_1C;
    u8 unknown_1D[0x3];
};
static_assert(sizeof(SoldierGlobals) == 0x20);
struct SceneNode {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 unknown_5D[0x11B];
    Ref<Object_19> field_178;
};
static_assert(sizeof(SceneNode) == 0x17C);
struct Object_19 {
    u8 unknown_0[0x160];
    Ref<Object_20> field_160;
};
static_assert(sizeof(Object_19) == 0x164);
struct Object_20 {
    u8 unknown_0[0xC];
    Ref<SceneNode> sceneNode_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct AnimClass {
    u8 unknown_0[0x3C];
    Ref<Object_25> field_3C;
    u8 unknown_40[0x130];
    Ref<Object_24> field_170;
    u8 unknown_174[0x4];
    Ref<Object_23> field_178;
};
static_assert(sizeof(AnimClass) == 0x17C);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct Object_23 {
    u8 unknown_0[0x160];
    Ref<Object_26> field_160;
};
static_assert(sizeof(Object_23) == 0x164);
struct Object_24 {
    u8 unknown_0[0x10];
    Ref<Object_31> field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 unknown_0[0x3C];
    Ref<Object_25> field_3C;
    u8 unknown_40[0x320];
    Ref<Object_28> field_360;
    u8 unknown_364[0x6C];
    Ref<Object_32> field_3D0;
};
static_assert(sizeof(Object_25) == 0x3D4);
struct Object_26 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_26) == 0x10);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_28 {
    u8 unknown_0[0x160];
    Ref<Object_29> field_160;
};
static_assert(sizeof(Object_28) == 0x164);
struct Object_29 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
