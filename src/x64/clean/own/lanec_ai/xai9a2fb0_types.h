// xai9a2fb0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a2fb0 {
#pragma pack(push, 1)
struct BotTaskCloseToShip;
struct BotStateDepthChargeAttackRun;
struct BotTask;
struct Object_4;
struct BotTaskDepthCharge;
struct Object_6;
struct BotStateDogfightAttackRun;
struct Object_9;
struct BotTaskDogfight;
struct DebugDraw;
struct Object_11;
struct EntityPose;
struct Object_13;
struct Observer;
struct BotApproachKamikaze;
struct Object_16;
struct Object_17;
struct BotTaskDropKamikaze;
struct Unit;
struct Object_20;
struct Object_21;
struct BotTaskKamikaze;
struct Object_23;
struct Object_24;
struct BotApproachLand;

struct BotTaskCloseToShip {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskCloseToShip) == 0x4);
struct BotStateDepthChargeAttackRun {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(BotStateDepthChargeAttackRun) == 0x24);
struct BotTask {
    u8 unknown_0[0x310];
    Ref<Object_4> field_310;
};
static_assert(sizeof(BotTask) == 0x314);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct BotTaskDepthCharge {
    u8 unknown_0[0x3F8];
    Ref<s32> field_3F8;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x3FC);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_6) == 0x10);
struct BotStateDogfightAttackRun {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(BotStateDogfightAttackRun) == 0x24);
struct Object_9 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct BotTaskDogfight {
    u8 unknown_0[0x310];
    Ref<Object_13> field_310;
    u8 unknown_314[0x49];
    u8 field_35D;
    u8 unknown_35E[0x12];
    float field_370;
    float field_374;
    float field_378;
    u8 unknown_37C[0x28];
    float field_3A4;
    float field_3A8;
    float field_3AC;
    Object_9 field_3B0;
    u8 field_3C8;
    u8 unknown_3C9[0x33];
    Ref<EntityPose> entityPose_3FC;
};
static_assert(sizeof(BotTaskDogfight) == 0x400);
struct DebugDraw {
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
};
static_assert(sizeof(DebugDraw) == 0x30);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_11 world;
    u8 unknown_F8[0x4];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x8DC];
    float field_9E4;
    float field_9E8;
};
static_assert(sizeof(EntityPose) == 0x9EC);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct BotApproachKamikaze {
    u8 unknown_0[0x4];
    Ref<Object_17> profile;
};
static_assert(sizeof(BotApproachKamikaze) == 0x8);
struct Object_16 {
    u8 unknown_0[0x2C];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(Object_16) == 0x30);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct BotTaskDropKamikaze {
    u8 unknown_0[0x310];
    Ref<Object_20> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x24];
    s32 field_424;
};
static_assert(sizeof(BotTaskDropKamikaze) == 0x428);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_21) == 0x10);
struct BotTaskKamikaze {
    u8 unknown_0[0x310];
    Ref<Object_23> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
};
static_assert(sizeof(BotTaskKamikaze) == 0x3FC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_24) == 0x10);
struct BotApproachLand {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
};
static_assert(sizeof(BotApproachLand) == 0x20);
#pragma pack(pop)
}
