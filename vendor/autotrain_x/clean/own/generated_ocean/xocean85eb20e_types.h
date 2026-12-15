// xocean85eb20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean85eb20e {
#pragma pack(push, 1)
struct MWaterMine;
struct Vector3f;
struct WaterMine;
struct Object_4;
struct Object_5;
struct UnitList;
struct Object_6;
struct Object_8;
struct SessionMessage;
struct Object_10;
struct Matrix;
struct EntityPose;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct CG;
struct Object_19;
struct Object_20;
struct UnitPartInstance;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct PointEffect;
struct Object_27;
struct Object_28;
struct GameWorld;
struct Object_30;
struct Node;

struct MWaterMine {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(MWaterMine) == 0xC8);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct WaterMine {
    u8 unknown_0[0x30];
    Ref<Object_6> field_30;
    u8 unknown_34[0x74];
    float field_A8;
    u8 unknown_AC[0x1C];
    u8 field_C8;
    u8 unknown_C9[0x33];
    Vector3f field_FC;
    u8 unknown_108[0x208];
    Ref<Object_4> field_310;
    Ref<Object_6> field_314;
    float field_318;
    float field_31C;
    float field_320;
    u8 unknown_324[0x30];
    u8 field_354;
    u8 unknown_355[0x10F];
    s32 field_464;
    Ref<Object_15> field_468;
    u8 field_46C;
    u8 unknown_46D[0x3];
};
static_assert(sizeof(WaterMine) == 0x470);
struct Object_4 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x10];
    s32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Object_5 {
    u8 unknown_0[0x19EC];
    s32 field_19EC;
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_5) == 0x1FE8);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_6 {
    u8 unknown_0[0x30];
    UnitList field_30;
    u8 unknown_34[0x30];
    Ref<Object_10> field_64;
    u8 unknown_68[0x70];
    float field_D8;
    float field_DC;
    Ref<Object_27> field_E0;
    float field_E4;
    float field_E8;
    u8 unknown_EC[0x124];
    UnitList field_210;
    u8 unknown_214[0x18];
    Ref<Object_14> field_22C;
    u8 unknown_230[0x58];
    UnitList field_288;
    Ref<Object_23> field_28C;
};
static_assert(sizeof(Object_6) == 0x290);
struct Object_8 {
    u32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct SessionMessage {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionMessage) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
    u8 unknown_114[0x200];
    Ref<Object_6> field_314;
    u8 unknown_318[0x3C];
    u8 field_354;
    u8 unknown_355[0x3F];
    Ref<Object_19> field_394;
    u8 unknown_398[0x1A0];
    Ref<Object_13> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_13 {
    u8 unknown_0[0xA0];
    float field_A0;
    float field_A4;
    float field_A8;
};
static_assert(sizeof(Object_13) == 0xAC);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x160];
    Ref<Object_22> field_160;
};
static_assert(sizeof(Object_15) == 0x164);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct CG {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CG) == 0x4);
struct Object_19 {
    u8 unknown_0[0x160];
    Ref<Object_20> field_160;
};
static_assert(sizeof(Object_19) == 0x164);
struct Object_20 {
    u8 unknown_0[0xC];
    Ref<Object_30> field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct Object_22 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
    Ref<WaterMine> waterMine_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    Ref<Object_27> field_0;
    Ref<void> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct PointEffect {
    Ref<Object_6> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_28) == 0xC);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
#pragma pack(pop)
}
