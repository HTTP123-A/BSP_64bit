// xships808ea0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships808ea0e {
#pragma pack(push, 1)
struct Object_1;
struct SingletonLifetime;
struct Object_3;
struct BSP;
struct Object_5;
struct Object_6;
struct RepairZoneArea;
struct EntityRegistry;
struct Object_9;
struct Entity;
struct SceneProperty;
struct Object_12;
struct Object_13;
struct Object_14;
struct ScenePath;
struct Object_17;
struct EntityPose;
struct Object_18;
struct Object_19;
struct ScenePropertyBag;

struct Object_1 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_3> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_3 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct BSP {
    u8 unknown_0[0x4];
    u8 order;
    u8 unknown_5[0x1];
    u16 field_6;
};
static_assert(sizeof(BSP) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x18];
    Ref<Object_19> field_18;
};
static_assert(sizeof(Object_6) == 0x1C);
struct RepairZoneArea {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<EntityPose> entityPose_14;
    Ref<ScenePath> scenePath_18;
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
};
static_assert(sizeof(RepairZoneArea) == 0x4C);
struct EntityRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityRegistry) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct SceneProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneProperty) == 0x4);
struct Object_12 {
    u8 unknown_0[0x6];
    u16 field_6;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct ScenePath {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePath) == 0x4);
struct Object_17 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_17 world;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_18 {
    s32 items_0[1];
    Ref<RepairZoneArea> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
