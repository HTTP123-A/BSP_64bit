// xai9c98c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9c98c0e {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateRegistry;
struct BotStateFollow;
struct BotApproachRetreat;
struct Object_5;
struct PilotCommand;
struct Object_7;
struct Object_8;
struct Bot;
struct FollowObserverMember;
struct LandSharedState;
struct BotTaskRetreat;
struct BotTask;
struct Object_14;
struct WeaponDirector;
struct Object_16;
struct EntityPose;
struct Object_18;
struct Object_19;
struct Unit;

struct PilotBot {
    Ref<Object_5> field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateRegistry {
    s32 profileWord00;
};
static_assert(sizeof(BotStateRegistry) == 0x4);
struct BotStateFollow {
    u32 table;
    Ref<BotApproachRetreat> botApproachRetreat_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(BotStateFollow) == 0x18);
struct BotApproachRetreat {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x64];
    BotStateRegistry field_6C;
    u8 unknown_70[0x10];
    BotStateFollow field_80;
    u8 unknown_98[0x4];
    BotStateFollow field_9C;
    BotStateFollow field_B4;
    BotStateFollow field_CC;
};
static_assert(sizeof(BotApproachRetreat) == 0xE4);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
    u8 unknown_C[0xC];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    u8 unknown_30[0x20];
    u32 field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct PilotCommand {
    u8 unknown_0[0x2B0];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x20];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Object_7 {
    u8 unknown_0[0x190];
    float field_190;
};
static_assert(sizeof(Object_7) == 0x194);
struct Object_8 {
    u8 unknown_0[0x66C];
    float field_66C;
};
static_assert(sizeof(Object_8) == 0x670);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct LandSharedState {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(LandSharedState) == 0x1C);
struct BotTaskRetreat {
    s32 field_0;
    Ref<Object_16> field_4;
    u8 unknown_8[0x64];
    BotStateRegistry field_6C;
    u8 unknown_70[0x10];
    LandSharedState field_80;
    LandSharedState field_9C;
    u8 unknown_B8[0x14];
    LandSharedState field_CC;
    u8 unknown_E8[0x228];
    Ref<BotStateFollow> botStateFollow_310;
    u8 unknown_314[0xE8];
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x4];
    Ref<Object_14> field_404;
    u8 unknown_408[0x5C];
    BotStateRegistry field_464;
    u8 unknown_468[0x10];
    BotStateFollow field_478;
    u8 unknown_490[0x34];
    BotStateFollow field_4C4;
    u8 unknown_4DC[0x80];
    float field_55C;
    float field_560;
};
static_assert(sizeof(BotTaskRetreat) == 0x564);
struct BotTask {
    u8 unknown_0[0x50];
    s32 field_50;
};
static_assert(sizeof(BotTask) == 0x54);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    Ref<Object_18> field_8;
    u8 unknown_C[0x44];
    float field_50;
    float field_54;
};
static_assert(sizeof(Object_16) == 0x58);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_18 {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(Object_18) == 0x26C);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x10];
    u32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
