// xai7b3dd0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai7b3dd0 {
#pragma pack(push, 1)
struct PilotBot;
struct BotApproachRocket;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct PilotCommand;
struct Object_8;
struct EntityPose;
struct Bot;
struct BotStateRocketAttackRun;
struct BotStateRocketGoAway;
struct Object_13;
struct Object_14;
struct Object_15;
struct Unit;
struct BotCondition;
struct Object_18;
struct BotTask;
struct Object_20;
struct BotStateRocketGoTowards;
struct Object_22;
struct Object_23;
struct BotTaskRocket;
struct DebugDraw;
struct FiringGunRegistry;
struct Matrix;
struct PlaneControlState;
struct Object_29;

struct PilotBot {
    Ref<Object_6> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachRocket {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(BotApproachRocket) == 0x24);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    float field_18;
    u8 unknown_1C[0x8];
    Vec3 field_24;
};
static_assert(sizeof(Object_5) == 0x30);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x10];
    float field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    u8 unknown_44[0x4];
    float field_48;
    u8 unknown_4C[0x8];
    float field_54;
};
static_assert(sizeof(Object_6) == 0x58);
struct PilotCommand {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x8];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_8 {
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
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0x1D4];
    float field_210;
    u8 unknown_214[0x450];
    float field_664;
    u8 unknown_668[0x8];
    float field_670;
    float field_674;
    float field_678;
};
static_assert(sizeof(Object_8) == 0x67C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_8 world;
    u8 unknown_748[0x29C];
    float field_9E4;
    float field_9E8;
};
static_assert(sizeof(EntityPose) == 0x9EC);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct BotStateRocketAttackRun {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateRocketAttackRun) == 0x24);
struct BotStateRocketGoAway {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    float field_30;
    s32 field_34;
    s32 field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
};
static_assert(sizeof(BotStateRocketGoAway) == 0x50);
struct Object_13 {
    float field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Object_20> field_C;
    Ref<BotTask> botTask_10;
    u8 unknown_14[0x4];
    Ref<BotTask> botTask_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x14];
    float field_34;
    u8 unknown_38[0x8];
    float field_40;
    float field_44;
    u8 unknown_48[0xC];
    float field_54;
    u8 unknown_58[0x18];
    Ref<Unit> unit_70;
    u8 unknown_74[0x60];
    s32 field_D4;
};
static_assert(sizeof(Object_15) == 0xD8);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct BotCondition {
    s32 field_0;
    u8 unknown_4[0x18];
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(BotCondition) == 0x28);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct BotTask {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(BotTask) == 0x2DC);
struct Object_20 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Object_20) == 0x36C);
struct BotStateRocketGoTowards {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    u8 unknown_8[0x10];
    float field_18;
    u8 unknown_1C[0x4];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(BotStateRocketGoTowards) == 0x24);
struct Object_22 {
    u8 unknown_0[0x8];
    Ref<Object_23> field_8;
    u8 unknown_C[0x2C];
    float field_38;
};
static_assert(sizeof(Object_22) == 0x3C);
struct Object_23 {
    u8 unknown_0[0x188];
    float field_188;
};
static_assert(sizeof(Object_23) == 0x18C);
struct BotTaskRocket {
    u8 unknown_0[0x35D];
    u8 field_35D;
    u8 unknown_35E[0x12];
    float field_370;
    float field_374;
    float field_378;
    u8 unknown_37C[0x80];
    Ref<EntityPose> entityPose_3FC;
};
static_assert(sizeof(BotTaskRocket) == 0x400);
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
struct FiringGunRegistry {
    s32 field_0;
};
static_assert(sizeof(FiringGunRegistry) == 0x4);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct PlaneControlState {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x1];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(PlaneControlState) == 0x3C);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 field_24;
    u8 field_25;
    u8 field_26;
    u8 unknown_27[0x1];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_29) == 0x3C);
#pragma pack(pop)
}
