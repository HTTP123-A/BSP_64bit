// xweapons9c40a0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons9c40a0 {
#pragma pack(push, 1)
struct BotTaskDiveBomb;
struct BotStateDiveBombAttackRun;
struct Object_4;
struct EntityPose;
struct Object_5;
struct Object_6;
struct Object_7;
struct Vector3f;
struct Object_9;
struct Unit;
struct Object_11;
struct Object_12;
struct BotTaskRetreat;
struct Object_14;
struct PilotBot;
struct Object_17;
struct BotTaskStrafe;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct PilotCommand;
struct Object_23;
struct Bot;
struct BotStateStrafeAttackRun;
struct DebugDraw;
struct Object_27;
struct Object_28;
struct Observer;
struct TakeoffTask;

struct BotTaskDiveBomb {
    u8 unknown_0[0x4];
    Ref<EntityPose> heading1c;
    u8 unknown_8[0x10];
    u8 field_18;
    u8 field_19;
    u8 unknown_1A[0x2];
    float field_1C;
    u8 unknown_20[0x2C];
    float field_4C;
    float field_50;
    float field_54;
    u8 unknown_58[0x2B8];
    Ref<Object_11> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x24];
    s32 field_424;
};
static_assert(sizeof(BotTaskDiveBomb) == 0x428);
struct BotStateDiveBombAttackRun {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(BotStateDiveBombAttackRun) == 0x24);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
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
    u8 unknown_3C[0x4];
    u8 field_40;
    u8 unknown_41[0x237];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x7];
    float field_284;
    u8 field_288;
    u8 unknown_289[0x7];
    float field_290;
    u8 field_294;
    u8 unknown_295[0x7];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x1F];
    s32 field_2CC;
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
};
static_assert(sizeof(Object_4) == 0x2DC);
struct EntityPose {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x8];
    Ref<Object_7> field_14;
    Ref<Object_4> field_18;
    u8 unknown_1C[0x10];
    s32 field_2C;
    u8 unknown_30[0x20];
    float field_50;
    u8 unknown_54[0x54];
    float field_A8;
    float field_AC;
    u8 unknown_B0[0x18];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_4 world;
    u8 unknown_3A8[0x49C];
    u8 field_844;
    u8 unknown_845[0x19F];
    float field_9E4;
    float field_9E8;
    u8 unknown_9EC[0x278];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct Object_5 {
    float field_0;
    u8 unknown_4[0x8];
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    u32 field_24;
};
static_assert(sizeof(Object_5) == 0x28);
struct Object_6 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x44];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    float field_54;
    u8 unknown_58[0x4];
    s32 field_5C;
    s32 field_60;
    float field_64;
    float field_68;
};
static_assert(sizeof(Object_7) == 0x6C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_9 {
    u8 unknown_0[0x1AC];
    float field_1AC;
};
static_assert(sizeof(Object_9) == 0x1B0);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_12) == 0x10);
struct BotTaskRetreat {
    u8 unknown_0[0x310];
    Ref<Object_14> field_310;
};
static_assert(sizeof(BotTaskRetreat) == 0x314);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct PilotBot {
    Ref<Object_21> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct Object_17 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_17) == 0x18);
struct BotTaskStrafe {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x2EF];
    Ref<Object_28> field_310;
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
    Object_17 field_3B0;
    u8 field_3C8;
    u8 unknown_3C9[0x2F];
    Ref<s32> field_3F8;
    Ref<EntityPose> entityPose_3FC;
    u8 unknown_400[0x3C];
    float field_43C;
};
static_assert(sizeof(BotTaskStrafe) == 0x440);
struct Object_18 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    float field_0;
    u8 unknown_4[0x4];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0x8];
    u32 field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_20) == 0x30);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x10];
    float field_30;
    u8 unknown_34[0x14];
    float field_48;
};
static_assert(sizeof(Object_21) == 0x4C);
struct PilotCommand {
    u8 unknown_0[0x2B0];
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
struct Object_23 {
    u8 unknown_0[0x678];
    float field_678;
};
static_assert(sizeof(Object_23) == 0x67C);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct BotStateStrafeAttackRun {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
};
static_assert(sizeof(BotStateStrafeAttackRun) == 0x24);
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
struct Object_27 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct TakeoffTask {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(TakeoffTask) == 0x1C);
#pragma pack(pop)
}
