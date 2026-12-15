// xscript839640_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript839640 {
#pragma pack(push, 1)
struct Object_1;
struct Object_4;
struct Object_5;
struct Shipyard;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Observer;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct SingleTurningGun;
struct SmallReconPlaneUnitInstance;
struct PlaneUnitInstance;
struct CommandTarget;
struct PlaneSquadronCommandBlock;
struct Object_22;
struct Object_24;
struct Math;
struct EntityPose;
struct Entity;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct EntityCommand;
struct MissionEvents;

struct Object_1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Shipyard {
    u8 unknown_0[0x770];
    Object_4 field_770;
    u8 unknown_77C[0x14];
    Object_5 field_790;
};
static_assert(sizeof(Shipyard) == 0x79C);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
    u8 unknown_C[0x14];
    u32 field_20;
};
static_assert(sizeof(Object_6) == 0x24);
struct Object_7 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_7) == 0x74);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_9> field_8;
    u8 unknown_C[0x40];
    u32 field_4C;
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_9 {
    u8 unknown_0[0x70];
    s32 field_70;
};
static_assert(sizeof(Object_9) == 0x74);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x18];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x14];
    Ref<Observer> observer_48;
};
static_assert(sizeof(Object_10) == 0x4C);
struct Object_11 {
    Ref<Observer> observer_0;
    u8 unknown_4[0x48];
    u32 field_4C;
};
static_assert(sizeof(Object_11) == 0x50);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Object_13 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x18];
    s32 field_2C;
    s32 field_30;
    u8 unknown_34[0x14];
    Ref<Observer> observer_48;
};
static_assert(sizeof(Object_13) == 0x4C);
struct Object_14 {
    Ref<Observer> observer_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(Object_16) == 0x20);
struct SingleTurningGun {
    u8 unknown_0[0x4D4];
    u8 field_4D4;
    u8 unknown_4D5[0x3];
};
static_assert(sizeof(SingleTurningGun) == 0x4D8);
struct SmallReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SmallReconPlaneUnitInstance) == 0x4);
struct PlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneUnitInstance) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x1];
    u8 isPlace;
    u8 unknown_2[0x2];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct PlaneSquadronCommandBlock {
    Ref<Entity> entity_0[22];
    u8 items_58[2];
    u8 unknown_5A[0x14A];
    Ref<Object_30> field_1A4;
    u8 unknown_1A8[0x7C];
    Ref<EntityPose> entityPose_224;
    u8 field_228;
    u8 unknown_229[0x3];
};
static_assert(sizeof(PlaneSquadronCommandBlock) == 0x22C);
struct Object_22 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_24 {
    Ref<Entity> entity_0;
};
static_assert(sizeof(Object_24) == 0x4);
struct Math {
    float field_0;
    u8 unknown_4[0x8];
    Object_24 field_C;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    u8 unknown_24[0x4];
    u8 items_28[2];
    u8 unknown_2A[0x2];
};
static_assert(sizeof(Math) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x7C];
    u8 field_184;
    u8 unknown_185[0x27];
    s32 field_1AC;
    u8 unknown_1B0[0x1AC];
    Ref<Object_29> field_35C;
    u8 unknown_360[0x8];
    u8 field_368;
    u8 field_369;
    u8 unknown_36A[0x66];
    Ref<EntityPose> entityPose_3D0;
};
static_assert(sizeof(EntityPose) == 0x3D4);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct Object_27 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x370];
    u32 field_370;
    u8 unknown_374[0x220];
    float field_594;
};
static_assert(sizeof(Object_28) == 0x598);
struct Object_29 {
    u8 unknown_0[0x26C];
    float field_26C;
};
static_assert(sizeof(Object_29) == 0x270);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct EntityCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityCommand) == 0x4);
struct MissionEvents {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionEvents) == 0x4);
#pragma pack(pop)
}
