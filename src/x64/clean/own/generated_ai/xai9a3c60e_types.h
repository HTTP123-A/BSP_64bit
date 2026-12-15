// xai9a3c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a3c60e {
#pragma pack(push, 1)
struct PilotBot;
struct FollowObserverMember;
struct BotStateRegistry;
struct BotStateMoveTo;
struct BotStateFollow;
struct BotStateDepthChargeAttackRun;
struct BotApproachDepthCharge;
struct PlaneClass;
struct PlaneSquadron;
struct Object_10;
struct BotStateDepthChargeGoAway;
struct Object_12;
struct Object_13;
struct EntityPose;
struct Object_15;
struct PilotCommand;
struct Object_17;
struct Bot;
struct Object_19;
struct Object_20;
struct CallbackOwner;
struct LandMoveToState;
struct LandSharedState;
struct BotTaskDepthCharge;
struct Object_25;
struct Object_26;
struct ArchiveReaderRef;
struct Object_28;

struct PilotBot {
    Ref<PlaneClass> planeClass_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct FollowObserverMember {
    float field_0;
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateMoveTo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateMoveTo) == 0x4);
struct BotStateFollow {
    s32 field_0;
    u8 unknown_4[0x94];
    float field_98;
    s32 field_9C;
};
static_assert(sizeof(BotStateFollow) == 0xA0);
struct BotStateDepthChargeAttackRun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateDepthChargeAttackRun) == 0x4);
struct BotApproachDepthCharge {
    u32 table;
    PilotBot dropBalance2c;
    Ref<Object_10> runSpeed30;
    Ref<PlaneSquadron> aimAltSpread34;
    u8 unknown_10[0x8];
    FollowObserverMember flyAbove40;
    float attackRange44;
    float range48;
    u8 unknown_24[0x8];
    s32 elapsed54;
    u8 unknown_30[0x4];
    float releaseBias5c;
    float runIn60;
    float fallLead64;
    s32 offTrack68;
    u8 unknown_44[0x8];
    s32 field_4C;
    u8 unknown_50[0x8];
    float field_58;
    float field_5C;
    float field_60;
    u8 unknown_64[0x10];
    u8 field_74;
    u8 unknown_75[0x1];
    u8 field_76;
    u8 unknown_77[0x15];
    float field_8C;
    u8 unknown_90[0x8];
    float field_98;
    u8 unknown_9C[0x60];
    BotStateRegistry field_FC;
    u8 unknown_100[0x10];
    BotStateMoveTo field_110;
    u8 unknown_114[0x38];
    BotStateFollow field_14C;
    u8 unknown_1EC[0x98];
    BotStateDepthChargeAttackRun field_284;
    u8 unknown_288[0x20];
    s32 field_2A8;
    Ref<BotApproachDepthCharge> botApproachDepthCharge_2AC;
    s32 field_2B0;
    s32 field_2B4;
    s32 field_2B8;
    s32 field_2BC;
    u8 unknown_2C0[0xC];
    s32 field_2CC;
    Ref<BotApproachDepthCharge> botApproachDepthCharge_2D0;
    s32 field_2D4;
    s32 field_2D8;
    s32 field_2DC;
    s32 field_2E0;
    u8 field_2E4;
    u8 field_2E5;
    u8 unknown_2E6[0x2];
    float field_2E8;
    BotStateFollow field_2EC;
    s32 field_38C;
    Ref<BotApproachDepthCharge> botApproachDepthCharge_390;
    s32 field_394;
    s32 field_398;
    s32 field_39C;
    s32 field_3A0;
    float field_3A4;
    s32 field_3A8;
    Ref<BotApproachDepthCharge> botApproachDepthCharge_3AC;
    s32 field_3B0;
    s32 field_3B4;
    s32 field_3B8;
    s32 field_3BC;
    float field_3C0;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x3C4);
struct PlaneClass {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<PlaneClass> planeClass_8;
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    s32 field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
    s32 field_40;
    u8 unknown_44[0x4];
    s32 field_48;
    u8 unknown_4C[0x4];
    float field_50;
    u8 unknown_54[0x4];
    float field_58;
    float field_5C;
    u8 unknown_60[0x14];
    u8 field_74;
    u8 unknown_75[0x1];
    u8 field_76;
    u8 unknown_77[0x1];
    s32 field_78;
    u8 unknown_7C[0x18];
    Ref<Object_19> field_94;
    u8 unknown_98[0xF8];
    s32 travelSpeed;
};
static_assert(sizeof(PlaneClass) == 0x194);
struct PlaneSquadron {
    u8 unknown_0[0x394];
    float field_394;
    u8 unknown_398[0x4C];
    s32 field_3E4;
};
static_assert(sizeof(PlaneSquadron) == 0x3E8);
struct Object_10 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_10) == 0x26C);
struct BotStateDepthChargeGoAway {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    u8 unknown_8[0x14];
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(BotStateDepthChargeGoAway) == 0x24);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Vec3 field_18;
    Vec3 field_24;
};
static_assert(sizeof(Object_12) == 0x30);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x38];
    s32 field_48;
};
static_assert(sizeof(Object_13) == 0x4C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
};
static_assert(sizeof(EntityPose) == 0x104);
struct Object_15 {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x2B];
    s32 field_2D8;
};
static_assert(sizeof(Object_15) == 0x2DC);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x8];
    float field_2C0;
    u8 unknown_2C4[0x4];
    float field_2C8;
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_17 {
    u8 unknown_0[0x674];
    float field_674;
};
static_assert(sizeof(Object_17) == 0x678);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct Object_19 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_19) == 0x60);
struct Object_20 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct LandSharedState {
    s32 field_0;
    Ref<BotTaskDepthCharge> botTaskDepthCharge_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    FollowObserverMember field_18;
    float field_1C;
    u8 unknown_20[0x78];
    float field_98;
    s32 field_9C;
};
static_assert(sizeof(LandSharedState) == 0xA0);
struct BotTaskDepthCharge {
    s32 state;
    u8 unknown_4[0x78];
    CallbackOwner field_7C;
    u8 unknown_80[0x7C];
    BotStateRegistry tt;
    u8 unknown_100[0x10];
    LandMoveToState field_110;
    u8 unknown_114[0x38];
    LandSharedState field_14C;
    u8 unknown_1EC[0x98];
    LandSharedState field_284;
    u8 unknown_324[0x68];
    LandSharedState field_38C;
};
static_assert(sizeof(BotTaskDepthCharge) == 0x42C);
struct Object_25 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_25) == 0x54);
struct Object_26 {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(Object_26) == 0x54);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
#pragma pack(pop)
}
