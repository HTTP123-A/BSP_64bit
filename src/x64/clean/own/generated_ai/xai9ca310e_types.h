// xai9ca310e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9ca310e {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachStrafe;
struct Matrix;
struct EntityPose;
struct Object_5;
struct Object_6;
struct PilotBot;
struct BotTaskStrafe;
struct BotTask;
struct Object_10;
struct BotStateStrafeAttackRun;
struct Vector3f;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Bot;
struct BotStateStrafeGoAway;
struct Object_19;
struct Object_20;
struct BotCondition;

struct BotApproachTargetRef {
    u8 unknown_0[0x18];
    s32 field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0xD];
    u8 field_41;
    u8 unknown_42[0x6];
    float field_48;
    float field_4C;
    float field_50;
    u8 unknown_54[0x10];
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(BotApproachTargetRef) == 0x74);
struct BotApproachStrafe {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<Object_10> field_8;
    Ref<Object_5> field_C;
    u8 unknown_10[0x4];
    Ref<Object_6> field_14;
    Ref<Object_14> field_18;
    u8 unknown_1C[0x4];
    Ref<PilotBot> pilotBot_20;
    u8 unknown_24[0x8];
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x8];
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
    u8 unknown_4C[0xC];
    BotApproachTargetRef field_58;
};
static_assert(sizeof(BotApproachStrafe) == 0xCC);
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
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_5 {
    u8 unknown_0[0x398];
    float field_398;
};
static_assert(sizeof(Object_5) == 0x39C);
struct Object_6 {
    u8 unknown_0[0xE0];
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
};
static_assert(sizeof(Object_6) == 0xF8);
struct PilotBot {
    Ref<BotTask> botTask_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotTaskStrafe {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
    u8 field_20;
    u8 unknown_21[0x53];
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(BotTaskStrafe) == 0x80);
struct BotTask {
    u8 unknown_0[0x4];
    Ref<EntityPose> ownerBot;
    Ref<Object_15> unit;
    u8 unknown_C[0x4];
    Ref<BotTask> currentState;
    u8 unknown_14[0x4];
    Ref<BotTask> attackDistance;
    Ref<Bot> attackFlag;
    u8 unknown_20[0x14];
    u32 field_34;
    u8 unknown_38[0x4];
    float field_3C;
    float field_40;
    float field_44;
    u8 unknown_48[0x4];
    float field_4C;
    u8 unknown_50[0x4];
    Ref<EntityPose> entityPose_54;
    u8 unknown_58[0x18];
    Ref<EntityPose> entityPose_70;
    u8 unknown_74[0x28];
    float field_9C;
    u8 unknown_A0[0x21C];
    float field_2BC;
    u8 unknown_2C0[0x10];
    s32 field_2D0;
};
static_assert(sizeof(BotTask) == 0x2D4);
struct Object_10 {
    u8 unknown_0[0x18C];
    float field_18C;
};
static_assert(sizeof(Object_10) == 0x190);
struct BotStateStrafeAttackRun {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateStrafeAttackRun) == 0x24);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    Vector3f field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_14 {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(Object_14) == 0x2DC);
struct Object_15 {
    u8 unknown_0[0x1EC];
    float field_1EC;
    u8 unknown_1F0[0x7C];
    float field_26C;
};
static_assert(sizeof(Object_15) == 0x270);
struct Object_16 {
    u8 unknown_0[0x674];
    float field_674;
    float field_678;
};
static_assert(sizeof(Object_16) == 0x67C);
struct Bot {
    u8 unknown_0[0x28];
    float field_28;
    u8 unknown_2C[0x14];
    float field_40;
    u8 unknown_44[0x18];
    float field_5C;
    float field_60;
    float field_64;
};
static_assert(sizeof(Bot) == 0x68);
struct BotStateStrafeGoAway {
    s32 field_0;
    PilotBot field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    u8 unknown_1C[0x4];
    float field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
};
static_assert(sizeof(BotStateStrafeGoAway) == 0x48);
struct Object_19 {
    float field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_20) == 0x10);
struct BotCondition {
    s32 field_0;
    u8 unknown_4[0x18];
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(BotCondition) == 0x28);
#pragma pack(pop)
}
