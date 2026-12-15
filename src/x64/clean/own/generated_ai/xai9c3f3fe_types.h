// xai9c3f3fe_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c3f3fe {
#pragma pack(push, 1)
struct FollowObserverMember;
struct BotStateDiveBomb;
struct PilotBot;
struct BotStateDiveBombAttackRun;
struct Object_5;
struct PilotCommand;
struct EntityPose;
struct Object_8;
struct Bot;
struct BotTaskDiveBomb;
struct GameTuning;
struct Unit;
struct Object_13;
struct PlaneClass;

struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateDiveBomb {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotStateDiveBomb) == 0x1C);
struct PilotBot {
    Ref<Object_5> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateDiveBombAttackRun {
    s32 field_0;
    PilotBot field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateDiveBombAttackRun) == 0x24);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<Bot> bot_C;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x30];
    float field_50;
    u8 unknown_54[0x58];
    float field_AC;
    u8 unknown_B0[0x4];
    s32 field_B4;
    u8 unknown_B8[0x4];
    float field_BC;
    s32 field_C0;
};
static_assert(sizeof(Object_5) == 0xC4);
struct PilotCommand {
    u8 unknown_0[0x278];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x13];
    float field_290;
    u8 field_294;
    u8 unknown_295[0x7];
    float field_29C;
    u8 field_2A0;
    u8 unknown_2A1[0x7];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0x3];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x740];
    u8 field_844;
    u8 unknown_845[0x41F];
    float field_C64;
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct Object_8 {
    u8 unknown_0[0x670];
    float field_670;
    float field_674;
};
static_assert(sizeof(Object_8) == 0x678);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct BotTaskDiveBomb {
    u8 unknown_0[0x4];
    Ref<GameTuning> heading1c;
    u8 unknown_8[0x10];
    float field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 unknown_30[0x68];
    float field_98;
    u8 field_9C;
    u8 unknown_9D[0x3];
};
static_assert(sizeof(BotTaskDiveBomb) == 0xA0);
struct GameTuning {
    u8 unknown_0[0x4];
    Ref<EntityPose> closeToCameraDist;
    Ref<PlaneClass> moveDetailLodError;
    Ref<Object_13> moveDetailRadius;
    u8 unknown_10[0x8];
    Ref<PilotCommand> deathModeChancesSpinning;
    Ref<Bot> deathModeChancesPowerloss;
    u8 unknown_20[0x28];
    Ref<Unit> soundFallPitchMaxSpdRatio;
    u8 unknown_4C[0x4];
    float soundFallPitchMax;
    u8 unknown_54[0x50];
    float planeCameraCockpitViewVMax;
    u8 unknown_A8[0x4];
    float planeCameraCockpitMaxHeadMoveDist;
    u8 unknown_B0[0x4];
    float planeCameraCockpitGunfireEffectTime;
    u8 unknown_B8[0x4];
    float planeCameraFovMaxSpeed;
    u8 unknown_C0[0x4];
    float planeCameraFovMaxSpdMul;
    u8 unknown_C8[0x4];
    s32 planeCameraFovMaxAccel;
    u8 unknown_D0[0x1];
    u8 field_D1;
    u8 unknown_D2[0x2];
};
static_assert(sizeof(GameTuning) == 0xD4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_13 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
};
static_assert(sizeof(Object_13) == 0x39C);
struct PlaneClass {
    u8 unknown_0[0x1EC];
    s32 field_1EC;
};
static_assert(sizeof(PlaneClass) == 0x1F0);
#pragma pack(pop)
}
