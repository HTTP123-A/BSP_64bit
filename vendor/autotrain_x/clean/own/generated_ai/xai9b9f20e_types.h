// xai9b9f20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9b9f20e {
#pragma pack(push, 1)
struct BotTaskPullUp;
struct Object_2;
struct BotTaskTightTurn;
struct Object_4;
struct BotTaskLeaveAlone;
struct BotTaskBarrelRoll;
struct BotTaskFlikFlak;
struct BotTaskGainAltitude;
struct Object_9;
struct Object_10;
struct EntityPose;
struct PlaneClass;
struct BotTaskConditioned;
struct ArchiveReaderRef;
struct Object_15;
struct BotTaskImmelmann;
struct Object_17;

struct BotTaskPullUp {
    u8 unknown_0[0x3FC];
    s32 field_3FC;
    s32 field_400;
    u8 field_404;
    u8 unknown_405[0x3];
};
static_assert(sizeof(BotTaskPullUp) == 0x408);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct BotTaskTightTurn {
    u8 unknown_0[0x27C];
    float field_27C;
    u8 field_280;
    u8 unknown_281[0x7];
    float field_288;
    u8 field_28C;
    u8 unknown_28D[0x13];
    float field_2A0;
    u8 field_2A4;
    u8 unknown_2A5[0x7];
    float field_2AC;
    u8 field_2B0;
    u8 unknown_2B1[0x17];
    float field_2C8;
    u8 unknown_2CC[0x4];
    s32 field_2D0;
    s32 field_2D4;
    s32 field_2D8;
    s32 field_2DC;
    u8 unknown_2E0[0x4];
    u32 field_2E4;
    u8 unknown_2E8[0xC];
    Ref<Object_4> field_2F4;
    u8 unknown_2F8[0x100];
    Ref<Object_17> field_3F8;
    float field_3FC;
    u8 unknown_400[0x4];
    u8 field_404;
    u8 unknown_405[0x3];
    u8 field_408;
    u8 unknown_409[0x3];
};
static_assert(sizeof(BotTaskTightTurn) == 0x40C);
struct Object_4 {
    u8 unknown_0[0xC64];
    float field_C64;
    s32 field_C68;
};
static_assert(sizeof(Object_4) == 0xC6C);
struct BotTaskLeaveAlone {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTaskLeaveAlone) == 0x4);
struct BotTaskBarrelRoll {
    u8 unknown_0[0x404];
    u8 field_404;
    u8 unknown_405[0x3];
    s32 field_408;
};
static_assert(sizeof(BotTaskBarrelRoll) == 0x40C);
struct BotTaskFlikFlak {
    u8 unknown_0[0x3FC];
    s32 field_3FC;
    u8 field_400;
    u8 unknown_401[0x3];
};
static_assert(sizeof(BotTaskFlikFlak) == 0x404);
struct BotTaskGainAltitude {
    u8 unknown_0[0x27C];
    float field_27C;
    u8 field_280;
    u8 unknown_281[0x13];
    float field_294;
    u8 field_298;
    u8 unknown_299[0x13];
    float field_2AC;
    u8 field_2B0;
    u8 unknown_2B1[0xF];
    float field_2C0;
    float field_2C4;
    float field_2C8;
    u8 unknown_2CC[0x4];
    s32 field_2D0;
    s32 field_2D4;
    u8 unknown_2D8[0x4];
    s32 field_2DC;
    u8 unknown_2E0[0x4];
    u32 field_2E4;
    u8 unknown_2E8[0xC];
    Ref<EntityPose> entityPose_2F4;
    Ref<PlaneClass> planeClass_2F8;
    u8 unknown_2FC[0xFC];
    Ref<EntityPose> entityPose_3F8;
    float field_3FC;
};
static_assert(sizeof(BotTaskGainAltitude) == 0x400);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    double field_0;
};
static_assert(sizeof(Object_10) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x8E4];
    float field_9EC;
    u8 unknown_9F0[0x278];
    float field_C68;
};
static_assert(sizeof(EntityPose) == 0xC6C);
struct PlaneClass {
    u8 unknown_0[0x18C];
    float cruiseSpeed;
};
static_assert(sizeof(PlaneClass) == 0x190);
struct BotTaskConditioned {
    s32 field_0;
    u8 unknown_4[0x3F4];
    s32 field_3F8;
};
static_assert(sizeof(BotTaskConditioned) == 0x3FC);
struct ArchiveReaderRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ArchiveReaderRef) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct BotTaskImmelmann {
    s32 field_0;
    u8 unknown_4[0x3F4];
    Ref<ArchiveReaderRef> archiveReaderRef_3F8;
};
static_assert(sizeof(BotTaskImmelmann) == 0x3FC);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
#pragma pack(pop)
}
