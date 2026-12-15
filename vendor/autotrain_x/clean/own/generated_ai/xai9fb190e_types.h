// xai9fb190e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9fb190e {
#pragma pack(push, 1)
struct Object_2;
struct BotApproachTargetRef;
struct Observer;
struct Object_4;
struct Object_5;
struct ArchiveReaderRef;
struct PilotBot;
struct GameTuning;
struct EntityPose;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct BotPathLegManager;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_23;
struct Object_22;
struct Object_20;
struct Object_24;
struct Object_25;
struct Object_26;
struct Unit;
struct BotApproach;
struct Object_29;
struct Object_30;
struct Object_31;
struct Vector3f;
struct Math;
struct Object_34;
struct Object_35;
struct Object_36;
struct Vector3;
struct Rocket;

struct Object_2 {
    s32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct BotApproachTargetRef {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
    Ref<Observer> observer_18;
    s32 field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Object_2 field_34;
    u8 field_40;
    u8 field_41;
    u8 unknown_42[0x2];
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
};
static_assert(sizeof(BotApproachTargetRef) == 0x74);
struct Observer {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    Ref<Observer> observer_0;
    Ref<BotApproachTargetRef> botApproachTargetRef_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct ArchiveReaderRef {
    u32 table;
    s32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(ArchiveReaderRef) == 0xC);
struct PilotBot {
    Ref<GameTuning> gameTuning_0;
    Ref<Object_26> field_4;
    Ref<Unit> unit_8;
    s32 field_C;
    float field_10;
    float field_14;
    u32 field_18;
    u8 unknown_1C[0x8];
    BotApproachTargetRef field_24;
};
static_assert(sizeof(PilotBot) == 0x98);
struct GameTuning {
    u8 unknown_0[0x4];
    Ref<EntityPose> closeToCameraDist;
    Ref<Object_11> moveDetailLodError;
    Ref<Object_14> moveDetailRadius;
    u8 unknown_10[0x8];
    Ref<Object_13> deathModeChancesSpinning;
};
static_assert(sizeof(GameTuning) == 0x1C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x434];
    Ref<Object_12> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_10 {
    u8 unknown_0[0x210];
    float field_210;
    u8 unknown_214[0x330];
    float field_544;
    float field_548;
};
static_assert(sizeof(Object_10) == 0x54C);
struct Object_11 {
    u8 unknown_0[0x1EC];
    float field_1EC;
    float field_1F0;
    u8 unknown_1F4[0x324];
    float field_518;
};
static_assert(sizeof(Object_11) == 0x51C);
struct Object_12 {
    u8 unknown_0[0x1EC];
    float field_1EC;
    float field_1F0;
};
static_assert(sizeof(Object_12) == 0x1F4);
struct Object_13 {
    u8 unknown_0[0x2BC];
    float field_2BC;
    u8 unknown_2C0[0x10];
    s32 field_2D0;
};
static_assert(sizeof(Object_13) == 0x2D4);
struct Object_14 {
    u8 unknown_0[0x394];
    float field_394;
};
static_assert(sizeof(Object_14) == 0x398);
struct BotPathLegManager {
    float vtable00;
    s32 field_4;
    u32 field_8;
    u32 field_C;
};
static_assert(sizeof(BotPathLegManager) == 0x10);
struct Object_16 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_16) == 0x60);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    float field_0;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_21 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_21) == 0x14);
struct Object_23 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_22 {
    Object_23 items_0[1];
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_20 {
    u8 items_0[12];
    Object_21 field_C;
};
static_assert(sizeof(Object_20) == 0x20);
struct Object_24 {
    Ref<Object_16> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_24) == 0x10);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x2F4];
    Ref<Unit> unit_2F4;
    u8 unknown_2F8[0xFC];
    Ref<Object_34> field_3F4;
};
static_assert(sizeof(Object_26) == 0x3F8);
struct Unit {
    u8 unknown_0[0x5C];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Unit) == 0x64);
struct BotApproach {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
    u8 unknown_8[0x20];
    float field_28;
};
static_assert(sizeof(BotApproach) == 0x2C);
struct Object_29 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_29) == 0xC);
struct Object_30 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    double field_0;
    float field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_34 {
    u8 unknown_0[0x30];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_34) == 0x38);
struct Object_35 {
    float field_0;
    float items_4[8];
    Math field_24;
    float field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_35) == 0x30);
struct Object_36 {
    u8 unknown_0[0x134];
    s32 field_134;
    s32 field_138;
    u8 items_13C[52];
};
static_assert(sizeof(Object_36) == 0x170);
struct Vector3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3) == 0x4);
struct Rocket {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Rocket) == 0x4);
#pragma pack(pop)
}
