// xai9a2920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a2920e {
#pragma pack(push, 1)
struct BotApproachCloseToShip;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotTaskCloseToShip;
struct GameTuning;
struct Object_5;
struct EntityPose;
struct CommandTarget;
struct Vector2f;
struct Unit;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct BotTask;
struct BotTaskDepthCharge;

struct BotApproachCloseToShip {
    s32 field_0;
    Ref<Unit> unit_4;
    u8 unknown_8[0x4];
    Ref<Object_5> field_C;
    u8 unknown_10[0x30];
    Ref<EntityPose> entityPose_40;
    u8 field_44;
    u8 unknown_45[0x3];
    float field_48;
    s32 field_4C;
};
static_assert(sizeof(BotApproachCloseToShip) == 0x50);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotTaskCloseToShip {
    s32 field_0;
    u8 unknown_4[0x308];
    u32 field_30C;
    Ref<BotStateMoveTo> botStateMoveTo_310;
    u8 unknown_314[0xE4];
    BotApproachCloseToShip field_3F8;
    BotStateRegistry field_448;
    u8 unknown_44C[0x10];
    BotStateMoveTo field_45C;
    u8 unknown_460[0x38];
    BotStateMoveTo field_498;
    u8 unknown_49C[0x94];
    u32 field_530;
    u8 unknown_534[0x1C];
    s32 field_550;
};
static_assert(sizeof(BotTaskCloseToShip) == 0x554);
struct GameTuning {
    float vtable;
    float closeToCameraDist;
    u8 unknown_8[0x8];
    u8 deathModeChancesExplosion;
    u8 field_11;
    u8 unknown_12[0x6];
    float deathModeChancesSpinning;
    float deathModeChancesPowerloss;
    u8 unknown_20[0xD];
    u8 field_2D;
    u8 field_2E;
    u8 unknown_2F[0x2];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(GameTuning) == 0x34);
struct Object_5 {
    u8 unknown_0[0x37C];
    u8 items_37C[50];
    u8 unknown_3AE[0x2];
};
static_assert(sizeof(Object_5) == 0x3B0);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
};
static_assert(sizeof(Vector2f) == 0x14);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x424];
    float field_424;
    float field_428;
};
static_assert(sizeof(Object_12) == 0x42C);
struct Object_13 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_13) == 0x54);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct BotTask {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTask) == 0x4);
struct BotTaskDepthCharge {
    u8 unknown_0[0xFC];
    BotStateRegistry tt;
    u8 unknown_100[0x10];
    u32 field_110;
    u8 unknown_114[0x38];
    u32 field_14C;
    u8 unknown_150[0x94];
    u32 field_1E4;
    u8 unknown_1E8[0x9C];
    u32 field_284;
    u8 unknown_288[0x20];
    u32 field_2A8;
    u8 unknown_2AC[0x20];
    u32 field_2CC;
    u8 unknown_2D0[0x1C];
    u32 field_2EC;
    u8 unknown_2F0[0x9C];
    u32 field_38C;
    u8 unknown_390[0x18];
    u32 field_3A8;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x3AC);
#pragma pack(pop)
}
