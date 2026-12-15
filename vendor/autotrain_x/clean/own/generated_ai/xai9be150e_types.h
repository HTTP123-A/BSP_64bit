// xai9be150e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9be150e {
#pragma pack(push, 1)
struct BotFollowParameters;
struct Object_2;
struct TargetObserver;
struct TimeFreqPair;
struct BotApproachMoveTo;
struct BotStateFollow;
struct Math;
struct Vector3;
struct PlaneSquadron;
struct Object_11;
struct Vector3f;
struct DebugDraw;
struct EntityPose;
struct Unit;
struct BotApproachDepthCharge;
struct Object_16;
struct Object_17;
struct BotApproach;
struct Object_19;
struct ArchiveWriterRef;
struct BotPathLegManager;
struct Object_22;
struct Object_23;
struct Vector2f;
struct PlaneClass;
struct ArchiveReaderRef;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct PilotBot;
struct BotTaskMoveTo;
struct Object_33;
struct PilotCommand;
struct Bot;
struct BotStateMoveToCircle;

struct BotFollowParameters {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0x2];
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
};
static_assert(sizeof(BotFollowParameters) == 0xA4);
struct Object_2 {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    u8 field_68;
    u8 field_69;
    u8 unknown_6A[0x2];
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
};
static_assert(sizeof(Object_2) == 0xA4);
struct TargetObserver {
    s32 vtable;
    s32 observerLinks;
    s32 field_8;
    s32 field_C;
    u8 active;
    u8 unknown_11[0x3];
    Ref<Unit> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct TimeFreqPair {
    float field_0;
    float field_4;
};
static_assert(sizeof(TimeFreqPair) == 0x8);
struct BotApproachMoveTo {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<PlaneClass> planeClass_8;
    Ref<Object_30> field_C;
    u8 unknown_10[0x1C];
    float field_2C;
    TargetObserver field_30;
    float field_48;
    float field_4C;
    float field_50;
    TimeFreqPair field_54;
    u8 field_5C;
    u8 unknown_5D[0x3];
    float field_60;
    float field_64;
    float field_68;
};
static_assert(sizeof(BotApproachMoveTo) == 0x6C);
struct BotStateFollow {
    u8 unknown_0[0x4];
    Ref<PlaneSquadron> planeSquadron_4;
    u8 unknown_8[0x10];
    TargetObserver field_18;
    float field_30;
    float field_34;
    float field_38;
    u8 unknown_3C[0x30];
    Ref<BotFollowParameters> botFollowParameters_6C;
    u8 unknown_70[0x14];
    u8 field_84;
    u8 field_85;
    u8 unknown_86[0x2];
    float field_88;
    float field_8C;
    float field_90;
    float field_94;
};
static_assert(sizeof(BotStateFollow) == 0x98);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Vector3) == 0x18);
struct PlaneSquadron {
    u8 unknown_0[0x4];
    Ref<EntityPose> dropKamikaze;
    Ref<PlaneClass> isSquadron;
    Ref<PlaneSquadron> issue;
    u8 unknown_10[0x8];
    Ref<PilotCommand> pilotCommand_18;
    Ref<Bot> bot_1C;
    u8 unknown_20[0x374];
    float field_394;
    u8 unknown_398[0x15];
    u8 field_3AD;
    u8 unknown_3AE[0x22];
    Ref<EntityPose> carrier;
    u8 unknown_3D4[0x10];
    s32 field_3E4;
};
static_assert(sizeof(PlaneSquadron) == 0x3E8);
struct Object_11 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct DebugDraw {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Vector3f field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(DebugDraw) == 0x24);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_11 world;
    u8 unknown_F8[0x4];
    DebugDraw field_FC;
    u8 unknown_120[0xB05];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(EntityPose) == 0xC28);
struct Unit {
    u32 table;
    s32 parent;
    u8 unknown_8[0xC0];
    u8 poseIsFresh;
    u8 unknown_C9[0x33];
    float worldPosition;
    u8 unknown_100[0x4];
    float field_104;
};
static_assert(sizeof(Unit) == 0x108);
struct BotApproachDepthCharge {
    u8 unknown_0[0x4];
    Ref<PlaneSquadron> dropBalance2c;
    u8 unknown_8[0x28];
    DebugDraw stickHalf58;
    u8 unknown_54[0xC];
    DebugDraw field_60;
    u8 unknown_84[0x1];
    u8 field_85;
    u8 unknown_86[0xA];
    float field_90;
    float field_94;
};
static_assert(sizeof(BotApproachDepthCharge) == 0x98);
struct Object_16 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct BotApproach {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x4];
    Ref<PlaneSquadron> planeSquadron_C;
    u8 unknown_10[0x18];
    float field_28;
    float field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x8];
    Ref<EntityPose> entityPose_44;
    Vec3 field_48;
    u8 unknown_54[0x10];
    float field_64;
};
static_assert(sizeof(BotApproach) == 0x68);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct ArchiveWriterRef {
    u32 table;
    s32 field_4;
    Ref<Object_19> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct BotPathLegManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotPathLegManager) == 0x4);
struct Object_22 {
    u8 unknown_0[0x37C];
    float field_37C;
    u8 unknown_380[0x1C0];
    s32 field_540;
    u8 unknown_544[0x12C];
    float field_670;
};
static_assert(sizeof(Object_22) == 0x674);
struct Object_23 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Vector2f {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x4];
    float field_10;
};
static_assert(sizeof(Vector2f) == 0x14);
struct PlaneClass {
    u8 unknown_0[0x18C];
    float cruiseSpeed;
    u8 unknown_190[0xD8];
    float field_268;
};
static_assert(sizeof(PlaneClass) == 0x26C);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_27 {
    s32 field_0;
    Unit field_4;
};
static_assert(sizeof(Object_27) == 0x10C);
struct Object_28 {
    Ref<Unit> unit_0;
    Ref<ArchiveReaderRef> archiveReaderRef_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    float field_0;
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x3A0];
    float field_3A0;
};
static_assert(sizeof(Object_30) == 0x3A4);
struct PilotBot {
    Ref<PlaneSquadron> planeSquadron_0;
};
static_assert(sizeof(PilotBot) == 0x4);
struct BotTaskMoveTo {
    u8 unknown_0[0x4];
    PilotBot field_4;
};
static_assert(sizeof(BotTaskMoveTo) == 0x8);
struct Object_33 {
    float field_0;
    s32 field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(Object_33) == 0x18);
struct PilotCommand {
    u8 unknown_0[0x26C];
    u8 field_26C;
    u8 unknown_26D[0x43];
    u8 field_2B0;
    u8 unknown_2B1[0x3];
    float field_2B4;
    u8 unknown_2B8[0x4];
    float field_2BC;
    u8 unknown_2C0[0x4];
    float field_2C4;
    u8 unknown_2C8[0x4];
    s32 field_2CC;
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
};
static_assert(sizeof(PilotCommand) == 0x2DC);
struct Bot {
    u8 unknown_0[0x40];
    float field_40;
};
static_assert(sizeof(Bot) == 0x44);
struct BotStateMoveToCircle {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
};
static_assert(sizeof(BotStateMoveToCircle) == 0x1C);
#pragma pack(pop)
}
