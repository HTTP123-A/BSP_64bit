// xai9d0c10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9d0c10e {
#pragma pack(push, 1)
struct BotStateTorpedoGoAway;
struct Object_2;
struct Object_3;
struct Object_4;
struct CallbackOwner;
struct BotStateRegistry;
struct LandMoveToState;
struct FollowObserverMember;
struct LandSharedState;
struct Object_11;
struct BotTaskTorpedo;
struct Object_12;
struct BotApproachTorpedo;
struct Unit;
struct PlaneSquadron;
struct EntityPose;
struct PilotBot;
struct BotStateTorpedoDone;
struct Math;
struct Vector2f;
struct Object_21;
struct Object_22;
struct Bot;

struct BotStateTorpedoGoAway {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    u8 unknown_8[0x10];
    float field_18;
    u8 unknown_1C[0x8];
    float field_24;
    u8 unknown_28[0x4];
    u32 field_2C;
};
static_assert(sizeof(BotStateTorpedoGoAway) == 0x30);
struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u32 field_18;
    float field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_2) == 0x28);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x80];
    float field_90;
    u8 unknown_94[0x9E];
    u8 field_132;
    u8 unknown_133[0x1];
};
static_assert(sizeof(Object_3) == 0x134);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct CallbackOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct BotStateRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct LandMoveToState {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandMoveToState) == 0x4);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct BotTaskTorpedo {
    s32 field_0;
    Ref<BotApproachTorpedo> botApproachTorpedo_4;
    u8 unknown_8[0x14];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x7C];
    CallbackOwner field_B4;
    u8 unknown_B8[0x80];
    BotStateRegistry field_138;
    u8 unknown_13C[0x10];
    LandMoveToState field_14C;
    u8 unknown_150[0x38];
    LandSharedState field_188;
    u8 unknown_1A4[0x7C];
    LandSharedState field_220;
    u8 unknown_23C[0x80];
    LandSharedState field_2BC;
    u8 unknown_2D8[0x8];
    LandSharedState field_2E0;
    u8 unknown_2FC[0x14];
    Ref<Object_11> field_310;
    u8 unknown_314[0x4];
    LandSharedState field_318;
    u8 unknown_334[0x14];
    LandSharedState field_348;
    u8 unknown_364[0x98];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x130];
    s32 field_530;
    u8 unknown_534[0x10];
    Object_11 field_544;
    u8 unknown_548[0x38];
    Object_11 field_580;
};
static_assert(sizeof(BotTaskTorpedo) == 0x584);
struct Object_12 {
    u8 unknown_0[0x438];
    float field_438;
    u8 unknown_43C[0x230];
    float field_66C;
};
static_assert(sizeof(Object_12) == 0x670);
struct BotApproachTorpedo {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<PlaneSquadron> planeSquadron_C;
    u8 unknown_10[0x4];
    Ref<PlaneSquadron> planeSquadron_14;
    Ref<Object_22> field_18;
    Ref<Object_21> field_1C;
    u8 unknown_20[0x4];
    float field_24;
    u8 unknown_28[0x4];
    s32 field_2C;
    u8 unknown_30[0x44];
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    u8 unknown_84[0xC];
    float field_90;
    u8 unknown_94[0x4];
    float field_98;
    float field_9C;
    float field_A0;
    s32 field_A4;
    u8 field_A8;
    u8 unknown_A9[0x23];
    Ref<Unit> unit_CC;
    u8 unknown_D0[0x62];
    u8 field_132;
    u8 unknown_133[0x1];
    float field_134;
};
static_assert(sizeof(BotApproachTorpedo) == 0x138);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct PlaneSquadron {
    u8 unknown_0[0x8];
    float isSquadron;
    u8 unknown_C[0x4];
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x37C];
    float field_394;
    u8 unknown_398[0x38];
    Ref<EntityPose> carrier;
    u8 unknown_3D4[0x10];
    s32 field_3E4;
};
static_assert(sizeof(PlaneSquadron) == 0x3E8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xB60];
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct PilotBot {
    Ref<BotApproachTorpedo> botApproachTorpedo_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateTorpedoDone {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    FollowObserverMember field_18;
    u8 unknown_1C[0x70];
    float field_8C;
    u8 unknown_90[0x8];
    float field_98;
};
static_assert(sizeof(BotStateTorpedoDone) == 0x9C);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
    u8 unknown_8[0x4];
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(Vector2f) == 0x18);
struct Object_21 {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Object_21) == 0x44);
struct Object_22 {
    u8 unknown_0[0x2BC];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    float field_2C8;
    s32 field_2CC;
    s32 field_2D0;
};
static_assert(sizeof(Object_22) == 0x2D4);
struct Bot {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2];
};
static_assert(sizeof(Bot) == 0x36C);
#pragma pack(pop)
}
