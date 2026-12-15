// xai9cdd00_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9cdd00 {
#pragma pack(push, 1)
struct PilotBot;
struct BotStateTorpedoAttackRun;
struct Object_3;
struct Object_4;
struct BotApproachTorpedo;
struct PilotCommand;
struct EntityPose;
struct Object_8;
struct Bot;
struct ReleaseTimer;
struct BotTaskTorpedo;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct BotStateTorpedoDone;
struct Unit;
struct Object_18;
struct Object_19;
struct Object_20;
struct OrientedRect;
struct Object_22;
struct World;

struct PilotBot {
    s32 field_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotStateTorpedoAttackRun {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BotStateTorpedoAttackRun) == 0x24);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct BotApproachTorpedo {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    s32 field_8;
    Ref<Bot> bot_C;
    u8 unknown_10[0x4];
    Ref<Object_12> field_14;
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x3C];
    float field_5C;
    float field_60;
    u8 unknown_64[0x10];
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    s32 field_84;
    float field_88;
    u8 unknown_8C[0x4];
    float field_90;
    float field_94;
    u8 unknown_98[0x8];
    float field_A0;
    s32 field_A4;
    u8 unknown_A8[0x1];
    u8 field_A9;
    u8 field_AA;
    u8 unknown_AB[0x21];
    Ref<Object_15> field_CC;
    u8 unknown_D0[0x60];
    u8 field_130;
    u8 unknown_131[0x1];
    u8 field_132;
    u8 unknown_133[0x1];
    float field_134;
    u8 unknown_138[0x50];
    float field_188;
    u8 unknown_18C[0x20];
    float field_1AC;
    u8 unknown_1B0[0x3C];
    s32 field_1EC;
    u8 unknown_1F0[0x6C];
    float field_25C;
    u8 unknown_260[0x8];
    float field_268;
    float field_26C;
};
static_assert(sizeof(BotApproachTorpedo) == 0x270);
struct PilotCommand {
    u8 unknown_0[0x264];
    float field_264;
    u8 unknown_268[0x10];
    float field_278;
    u8 field_27C;
    u8 unknown_27D[0x2B];
    float field_2A8;
    u8 field_2AC;
    u8 unknown_2AD[0xF];
    float field_2BC;
    float field_2C0;
    float field_2C4;
    float field_2C8;
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0xC];
    float field_2E8;
};
static_assert(sizeof(PilotCommand) == 0x2EC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    u32 field_FC;
    float field_100;
    u8 unknown_104[0xB60];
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
struct ReleaseTimer {
    float field_0;
    s32 field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    float field_10;
};
static_assert(sizeof(ReleaseTimer) == 0x14);
struct BotTaskTorpedo {
    u8 unknown_0[0x4];
    PilotBot field_4;
    u8 unknown_8[0x10];
    ReleaseTimer field_18;
    float field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x2D8];
    Ref<Object_19> field_310;
    u8 unknown_314[0xE4];
    Ref<s32> field_3F8;
    Ref<Unit> unit_3FC;
    u8 unknown_400[0x24];
    s32 field_424;
};
static_assert(sizeof(BotTaskTorpedo) == 0x428);
struct Object_12 {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct Object_13 {
    float field_0;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x19CC];
    Ref<World> world_19CC;
};
static_assert(sizeof(Object_14) == 0x19D0);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct BotStateTorpedoDone {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
    u8 unknown_8[0x90];
    float field_98;
};
static_assert(sizeof(BotStateTorpedoDone) == 0x9C);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
    u8 unknown_8[0x24];
    s32 field_2C;
};
static_assert(sizeof(Object_18) == 0x30);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_20) == 0x10);
struct OrientedRect {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(OrientedRect) == 0x40);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
#pragma pack(pop)
}
