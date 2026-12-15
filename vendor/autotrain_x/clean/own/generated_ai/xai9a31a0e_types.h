// xai9a31a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9a31a0e {
#pragma pack(push, 1)
struct PilotBot;
struct BotApproachTargetRef;
struct BotApproachDepthCharge;
struct Object_4;
struct EntityPose;
struct Object_6;
struct PlaneClass;
struct ArchiveReaderRef;
struct Object_9;
struct BotStateDepthChargeAttackRun;
struct Unit;
struct PilotCommand;
struct Bot;
struct FollowObserverMember;
struct BotStateFollow;
struct Object_16;
struct Object_17;

struct PilotBot {
    Ref<Unit> unit_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotApproachTargetRef {
    u8 unknown_0[0x1C];
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0x19];
    u8 field_41;
    u8 unknown_42[0x6];
    float field_48;
    float field_4C;
    float field_50;
};
static_assert(sizeof(BotApproachTargetRef) == 0x54);
struct BotApproachDepthCharge {
    s32 speedRatio24;
    PilotBot dropBalance2c;
    Ref<PlaneClass> runSpeed30;
    u8 unknown_C[0x8];
    Ref<Object_4> aimAltBase3c;
    float flyAbove40;
    u8 unknown_1C[0x8];
    float bearing4c;
    u8 unknown_28[0x4];
    s32 elapsed54;
    float stickHalf58;
    float releaseBias5c;
    float runIn60;
    float fallLead64;
    float offTrack68;
    float projError6c;
    float lostTimer70;
    float field_4C;
    float weaponSelect78;
    float ref;
    float field_58;
    float field_5C;
    u8 unknown_60[0x8];
    float field_68;
    float field_6C;
    float field_70;
    u8 field_74;
    u8 field_75;
    u8 field_76;
    u8 unknown_77[0x1];
    s32 field_78;
    BotApproachTargetRef field_7C;
    u8 unknown_D0[0x20];
    float field_F0;
    float field_F4;
    float field_F8;
};
static_assert(sizeof(BotApproachDepthCharge) == 0xFC);
struct Object_4 {
    u8 unknown_0[0xC0];
    float field_C0;
    float field_C4;
    float field_C8;
    u8 unknown_CC[0x4];
    float field_D0;
};
static_assert(sizeof(Object_4) == 0xD4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_6 {
    u8 unknown_0[0x494];
    float field_494;
    float field_498;
    s32 field_49C;
    s32 field_4A0;
    u8 unknown_4A4[0x4];
    float field_4A8;
    u8 unknown_4AC[0xC];
    float field_4B8;
    u8 unknown_4BC[0x1B4];
    float field_670;
};
static_assert(sizeof(Object_6) == 0x674);
struct PlaneClass {
    u8 unknown_0[0x268];
    float field_268;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct BotStateDepthChargeAttackRun {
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
static_assert(sizeof(BotStateDepthChargeAttackRun) == 0x24);
struct Unit {
    u8 unknown_0[0x4];
    Ref<Object_16> parent;
    Ref<Object_17> right;
    Ref<Bot> unit;
    u8 unknown_10[0x8];
    Ref<PilotCommand> paletteRetains;
    Ref<Bot> paletteModelsRemaining;
    u8 unknown_20[0x14];
    float field_34;
    s32 field_38;
    float field_3C;
    float field_40;
    u8 unknown_44[0x4];
    s32 firstChild;
    s32 field_4C;
    float sessionNumber;
    u8 unknown_54[0x24];
    s32 field_78;
};
static_assert(sizeof(Unit) == 0x7C);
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
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    u8 unknown_2D0[0x8];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct FollowObserverMember {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FollowObserverMember) == 0x4);
struct BotStateFollow {
    u8 unknown_0[0x18];
    FollowObserverMember field_18;
};
static_assert(sizeof(BotStateFollow) == 0x1C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x190];
    float field_190;
    u8 unknown_194[0xC8];
    float field_25C;
};
static_assert(sizeof(Object_17) == 0x260);
#pragma pack(pop)
}
