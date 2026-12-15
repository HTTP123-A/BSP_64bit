// xai99c8b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai99c8b0e {
#pragma pack(push, 1)
struct PilotPlan;
struct BotTaskGun;
struct Math;
struct PilotAvoidBands;
struct PilotBot;
struct BotTask;
struct Object_7;
struct Object_8;
struct Object_9;
struct PlaneClass;
struct Object_12;
struct Plane;
struct BotTaskRocket;
struct Object_14;
struct BotTaskFactory;
struct SizedStoragePool;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct CharacterString;
struct ObservedOwnerBase;
struct BotApproachCloseToShip;
struct BotTaskCloseToShip;
struct EntityPose;

struct PilotPlan {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PilotPlan) == 0x4);
struct BotTaskGun {
    u8 unknown_0[0x2C];
    float f2c;
    float f30;
    float f34;
    float f38;
};
static_assert(sizeof(BotTaskGun) == 0x3C);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct PilotAvoidBands {
    u8 unknown_0[0xC8];
};
static_assert(sizeof(PilotAvoidBands) == 0xC8);
struct PilotBot {
    u8 unknown_0[0x4];
    PilotAvoidBands items_4[3];
    Math field_25C;
    s32 field_260;
    float field_264;
    u8 unknown_268[0x4];
    s32 field_26C;
    u8 unknown_270[0x74];
    u8 field_2E4;
    u8 unknown_2E5[0xF];
    Ref<Plane> plane_2F4;
    Ref<PlaneClass> planeClass_2F8;
    Ref<Object_19> field_2FC;
    u8 unknown_300[0xE8];
    float field_3E8;
    float field_3EC;
};
static_assert(sizeof(PilotBot) == 0x3F0);
struct BotTask {
    s32 kind;
    PilotPlan ownerBot;
    u8 unknown_8[0x264];
    s32 field_26C;
    u8 unknown_270[0x50];
    float field_2C0;
    u8 unknown_2C4[0x8];
    s32 field_2CC;
    u8 unknown_2D0[0x14];
    u32 field_2E4;
    u8 unknown_2E8[0x8];
    Ref<Object_20> field_2F0;
    u8 unknown_2F4[0xC];
    s32 field_300;
    float field_304;
    float field_308;
    s32 field_30C;
    s32 field_310;
    BotTaskGun field_314;
    u8 unknown_350[0x3C];
    PilotBot field_38C;
};
static_assert(sizeof(BotTask) == 0x77C);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x2C];
    s32 field_34;
};
static_assert(sizeof(Object_7) == 0x38);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x220];
    float field_220;
    s32 field_224;
    s32 field_228;
    s32 field_22C;
    float field_230;
};
static_assert(sizeof(Object_9) == 0x234);
struct PlaneClass {
    u8 unknown_0[0x188];
    float topSpeed;
};
static_assert(sizeof(PlaneClass) == 0x18C);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Plane {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x5];
    u8 dead;
    u8 unknown_5E[0x4C2];
    u8 copiesLeader;
    u8 unknown_521[0x20B];
    Object_12 wheels;
    u8 unknown_730[0x1D0];
    s32 field_900;
    u8 unknown_904[0x364];
    float bank;
};
static_assert(sizeof(Plane) == 0xC6C);
struct BotTaskRocket {
    u8 unknown_0[0x2E4];
    s32 field_2E4;
};
static_assert(sizeof(BotTaskRocket) == 0x2E8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct BotTaskFactory {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Ref<BotTaskFactory> botTaskFactory_C;
};
static_assert(sizeof(BotTaskFactory) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_17 {
    u8 unknown_0[0x5FC];
    Ref<Object_18> field_5FC;
};
static_assert(sizeof(Object_17) == 0x600);
struct Object_18 {
    u8 unknown_0[0x908];
    s32 field_908;
};
static_assert(sizeof(Object_18) == 0x90C);
struct Object_19 {
    u8 unknown_0[0x3A4];
    u8 field_3A4;
    u8 unknown_3A5[0x3];
};
static_assert(sizeof(Object_19) == 0x3A8);
struct Object_20 {
    u8 unknown_0[0xC68];
    s32 field_C68;
};
static_assert(sizeof(Object_20) == 0xC6C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct ObservedOwnerBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObservedOwnerBase) == 0x4);
struct BotApproachCloseToShip {
    s32 field_0;
    u8 unknown_4[0x28];
    ObservedOwnerBase field_2C;
};
static_assert(sizeof(BotApproachCloseToShip) == 0x30);
struct BotTaskCloseToShip {
    u8 unknown_0[0x4];
    Ref<EntityPose> entityPose_4;
    u8 unknown_8[0x38];
    Ref<EntityPose> entityPose_40;
};
static_assert(sizeof(BotTaskCloseToShip) == 0x44);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
#pragma pack(pop)
}
