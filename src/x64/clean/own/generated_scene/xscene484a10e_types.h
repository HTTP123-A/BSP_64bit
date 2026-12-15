// xscene484a10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene484a10e {
#pragma pack(push, 1)
struct QuadTree;
struct Object_2;
struct Object_4;
struct Object_3;
struct Object_5;
struct MissionEntity;
struct Object_8;
struct ListNode;
struct Object_9;
struct ClassEntity37;
struct PointEffect;
struct Object_12;
struct SceneTrafficRuntime;
struct Object_14;
struct Game;
struct Object_16;
struct SoldierClass;
struct Object_18;
struct Object_19;
struct Object_20;
struct VehicleVisualClass;
struct Object_22;
struct TrafficBounds;
struct Object_24;
struct Manager21D0;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Matrix;
struct Landscape;
struct SceneNode;
struct Object_35;
struct TrafficRuntime;
struct Object_36;

struct QuadTree {
    u8 unknown_0[0x4C];
    Ref<Object_3> field_4C;
    u8 unknown_50[0x2C];
    float field_7C;
};
static_assert(sizeof(QuadTree) == 0x80);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_3 {
    u8 items_0[1];
};
static_assert(sizeof(Object_3) == 0x1);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<MissionEntity>> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct MissionEntity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEntity) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct ListNode {
    u32 table;
    u8 unknown_4[0x4];
    Ref<ListNode> warning;
    Object_8 field_C;
};
static_assert(sizeof(ListNode) == 0x18);
struct Object_9 {
    Ref<Object_9> field_0;
    Ref<Ref<Object_9>> field_4;
    Ref<ListNode> listNode_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct ClassEntity37 {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x150];
    Ref<Object_12> field_178;
    u8 unknown_17C[0x4];
    Ref<PointEffect> pointEffect_180;
};
static_assert(sizeof(ClassEntity37) == 0x184);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct SceneTrafficRuntime {
    u8 unknown_0[0xE4];
    Ref<s32> field_E4;
    s32 field_E8;
    u8 unknown_EC[0x8];
    s32 field_F4;
    s32 field_F8;
    u8 unknown_FC[0x70];
    s32 field_16C;
};
static_assert(sizeof(SceneTrafficRuntime) == 0x170);
struct Object_14 {
    Ref<Object_16> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Game {
    u8 unknown_0[0x21D0];
    s32 sounds;
};
static_assert(sizeof(Game) == 0x21D4);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct SoldierClass {
    Ref<u8> field_0;
    s32 field_4;
};
static_assert(sizeof(SoldierClass) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x8];
    SoldierClass field_C;
    SoldierClass field_14;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<u8> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Object_19 field_4;
};
static_assert(sizeof(Object_20) == 0xC);
struct VehicleVisualClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleVisualClass) == 0x4);
struct Object_22 {
    u8 unknown_0[0x54];
    Ref<u8> field_54;
};
static_assert(sizeof(Object_22) == 0x58);
struct TrafficBounds {
    u8 unknown_0[0x70];
    float field_70;
    float field_74;
    float field_78;
};
static_assert(sizeof(TrafficBounds) == 0x7C);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Manager21D0 {
    u8 unknown_0[0x8];
    Ref<Object_26> field_8;
};
static_assert(sizeof(Manager21D0) == 0xC);
struct Object_26 {
    u8 unknown_0[0x10];
    Ref<Object_27> field_10;
};
static_assert(sizeof(Object_26) == 0x14);
struct Object_27 {
    Ref<Object_27> field_0;
    u8 unknown_4[0x4];
    Ref<Object_28> field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u32 field_0;
    Ref<Object_30> field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 field_0;
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_30) == 0x8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Landscape {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Matrix field_74;
    u8 unknown_78[0x2C];
    float spatialOwner230;
    float spatialShapes;
    float spatialShapeCount2dc;
    u8 unknown_B0[0x18];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Landscape) == 0x110);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct TrafficRuntime {
    u8 unknown_0[0x6C];
    Object_35 field_6C;
};
static_assert(sizeof(TrafficRuntime) == 0x78);
struct Object_36 {
    Ref<Object_36> field_0;
    Ref<Object_36> field_4;
    Ref<MissionEntity> missionEntity_8;
};
static_assert(sizeof(Object_36) == 0xC);
#pragma pack(pop)
}
