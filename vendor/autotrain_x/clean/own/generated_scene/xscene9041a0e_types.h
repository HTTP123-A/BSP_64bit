// xscene9041a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene9041a0e {
#pragma pack(push, 1)
struct World;
struct ScoreTable;
struct MissionScoreRecord;
struct MissionResult;
struct LuaVariantVector;
struct MissionLua;
struct Object_8;
struct MMultiPlayer;
struct Game;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_15;
struct Object_14;
struct Object_16;
struct Entity;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct EntityPose;
struct Object_23;
struct ScenePropertyBagRef;
struct ScenePropertyBag;
struct Object_26;
struct SceneNode;
struct EntityChain;
struct SzurkeNyil;
struct Target;

struct World {
    u8 unknown_0[0x4];
    Ref<EntityChain> gravity;
};
static_assert(sizeof(World) == 0x8);
struct ScoreTable {
    u8 unknown_0[0x1468];
    float field_1468;
};
static_assert(sizeof(ScoreTable) == 0x146C);
struct MissionScoreRecord {
    u8 unknown_0[0x284];
    u32 field_284;
};
static_assert(sizeof(MissionScoreRecord) == 0x288);
struct MissionResult {
    u8 unknown_0[0x4];
    MissionScoreRecord score;
    u8 unknown_28C[0x1198];
    s32 field_1424;
    u8 unknown_1428[0x78];
    float field_14A0;
    u8 field_14A4;
    u8 field_14A5;
    u8 unknown_14A6[0xA];
    u8 items_14B0[1];
    u8 unknown_14B1[0x3];
};
static_assert(sizeof(MissionResult) == 0x14B4);
struct LuaVariantVector {
    s32 data;
    s32 size;
    s32 capacity;
};
static_assert(sizeof(LuaVariantVector) == 0xC);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_8 {
    s32 field_0;
};
static_assert(sizeof(Object_8) == 0x4);
struct MMultiPlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MMultiPlayer) == 0x4);
struct Game {
    u8 unknown_0[0x18CC];
    Ref<Object_11> players[393];
    MMultiPlayer session;
    u8 unknown_1EF4[0xF0];
    s32 sessionMode;
    u8 unknown_1FE8[0x30];
    u8 field_2018;
    u8 unknown_2019[0x187];
    s32 scoring;
    Ref<SzurkeNyil> sightings[1];
};
static_assert(sizeof(Game) == 0x21A8);
struct Object_11 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x1F];
    s32 field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u8 unknown_18[0x4C];
    s32 field_64;
    s32 field_68;
    u8 unknown_6C[0x218];
    u32 field_284;
};
static_assert(sizeof(Object_12) == 0x288);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_14 {
    u8 unknown_0[0x170];
    Object_15 field_170;
    u8 unknown_174[0xC];
    u32 field_180;
};
static_assert(sizeof(Object_14) == 0x184);
struct Object_16 {
    u8 unknown_0[0x74];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(Object_16) == 0x78);
struct Entity {
    u8 unknown_0[0x3C];
    Ref<Object_26> parent;
    u8 unknown_40[0x1D];
    u8 gone;
    u8 unknown_5E[0x4DA];
    Ref<Object_18> unitClass;
};
static_assert(sizeof(Entity) == 0x53C);
struct Object_18 {
    u8 unknown_0[0x178];
    Ref<Target> target_178;
};
static_assert(sizeof(Object_18) == 0x17C);
struct Object_19 {
    u8 unknown_0[0x538];
    Ref<Object_20> field_538;
};
static_assert(sizeof(Object_19) == 0x53C);
struct Object_20 {
    u8 unknown_0[0x178];
    s32 field_178;
};
static_assert(sizeof(Object_20) == 0x17C);
struct Object_21 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct EntityPose {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityPose) == 0x4);
struct Object_23 {
    u8 unknown_0[0x49C];
    float field_49C;
};
static_assert(sizeof(Object_23) == 0x4A0);
struct ScenePropertyBagRef {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ScenePropertyBagRef) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_26 {
    u8 unknown_0[0x3C];
    Ref<Object_26> field_3C;
};
static_assert(sizeof(Object_26) == 0x40);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
    Ref<SceneNode> mask;
    u8 unknown_4C[0x10];
    u8 field_5C;
    u8 unknown_5D[0x1];
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(SceneNode) == 0x60);
struct EntityChain {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityChain) == 0x4);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct Target {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Target) == 0x4);
#pragma pack(pop)
}
