// xocean7cba50e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean7cba50e {
#pragma pack(push, 1)
struct PlaneFlightController;
struct Plane;
struct Object_4;
struct Object_6;
struct Object_5;
struct Object_7;
struct Vector3f;
struct Object_8;
struct Object_10;
struct ReconPlaneUnitInstance;
struct Object_13;
struct PlaneBowWaveDefinition;
struct Object_14;
struct Object_15;
struct PlaneBowWave;
struct PlaneBowWaveVector;
struct Object_18;
struct Bad_alloc_std;
struct PointEffect;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct UnitMessage;
struct SubmarineUnit;
struct SessionMessage;
struct Object_30;
struct UnitWake;
struct Object_32;
struct Object_31;
struct EntityPose;
struct UnitInstance;
struct Object_35;
struct GameWorld;
struct Object_37;
struct Object_38;

struct PlaneFlightController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneFlightController) == 0x4);
struct Plane {
    u8 unknown_0[0x5D];
    u8 dead;
    u8 unknown_5E[0x6A];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    u32 axisX;
    u8 unknown_D0[0x30];
    float field_100;
    u8 unknown_104[0x434];
    Ref<Object_5> field_538;
    u8 unknown_53C[0x1F0];
    Ref<Object_10> wheels;
    u8 unknown_730[0x40];
    u8 stock;
    u8 unknown_771[0x18F];
    s32 field_900;
    u8 unknown_904[0x8];
    float field_90C;
    u8 unknown_910[0x1];
    u8 field_911;
    u8 unknown_912[0x12A];
    u32 field_A3C;
    u8 unknown_A40[0x70];
    PlaneFlightController field_AB0;
    u8 unknown_AB4[0x18];
    float lateralMotion;
    u8 unknown_AD0[0x140];
    float field_C10;
    u8 unknown_C14[0x50];
    float pitch;
    float bank;
};
static_assert(sizeof(Plane) == 0xC6C);
struct Object_4 {
    u8 unknown_0[0xA4];
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    u8 unknown_B4[0x4];
    s32 field_B8;
    u8 unknown_BC[0x8];
    float field_C4;
};
static_assert(sizeof(Object_4) == 0xC8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_5 {
    u8 unknown_0[0x184];
    float field_184;
    u8 unknown_188[0x10];
    float field_198;
    float field_19C;
    u8 unknown_1A0[0x368];
    float field_508;
    u8 unknown_50C[0x44];
    Object_6 field_550;
    Ref<Object_23> field_558;
    u8 unknown_55C[0x60];
    Ref<Object_8> field_5BC;
    s32 field_5C0;
};
static_assert(sizeof(Object_5) == 0x5C4);
struct Object_7 {
    u8 unknown_0[0x24C];
    float field_24C;
};
static_assert(sizeof(Object_7) == 0x250);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_8 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    u8 unknown_8[0x19E4];
    s32 field_19EC;
    Ref<GameWorld> gameWorld_19F0;
    u8 unknown_19F4[0x5F0];
    s32 field_1FE4;
};
static_assert(sizeof(Object_8) == 0x1FE8);
struct Object_10 {
    u8 unknown_0[0x24];
    s32 field_24;
};
static_assert(sizeof(Object_10) == 0x28);
struct ReconPlaneUnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ReconPlaneUnitInstance) == 0x4);
struct Object_13 {
    float field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct PlaneBowWaveDefinition {
    Ref<Object_15> effectDefinition;
    u8 unknown_4[0x8];
    Object_13 field_C;
};
static_assert(sizeof(PlaneBowWaveDefinition) == 0x20);
struct Object_14 {
    Ref<Object_15> field_0;
    float field_4;
    float field_8;
    float field_C;
    Ref<PlaneBowWaveDefinition> planeBowWaveDefinition_10;
    Ref<PlaneBowWaveVector> planeBowWaveVector_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct PlaneBowWave {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneBowWave) == 0x4);
struct PlaneBowWaveVector {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<PlaneBowWaveDefinition> planeBowWaveDefinition_8;
    s32 field_C;
};
static_assert(sizeof(PlaneBowWaveVector) == 0x10);
struct Object_18 {
    Ref<Object_15> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct PointEffect {
    Ref<Object_25> field_0;
    Ref<Plane> plane_4;
    u8 unknown_8[0x24];
    s32 field_2C;
    u8 unknown_30[0x20];
    float field_50;
    float field_54;
    float field_58;
    u8 unknown_5C[0xC];
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
};
static_assert(sizeof(PointEffect) == 0x80);
struct Object_21 {
    Ref<Object_24> field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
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
};
static_assert(sizeof(Object_22) == 0x40);
struct Object_23 {
    Ref<Object_8> field_0;
    float field_4;
    float field_8;
    float field_C;
    u32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_24) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct UnitMessage {
    s32 table;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 unitId;
    u8 isFromGuest;
    u8 unknown_1B[0x1];
    float field_1C;
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
};
static_assert(sizeof(UnitMessage) == 0x28);
struct SubmarineUnit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SubmarineUnit) == 0x4);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
};
static_assert(sizeof(SessionMessage) == 0x1C);
struct Object_30 {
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
    float field_68;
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
    u8 unknown_A0[0x1C];
    u8 field_BC;
    u8 unknown_BD[0x33];
    float field_F0;
};
static_assert(sizeof(Object_30) == 0xF4);
struct UnitWake {
    u8 unknown_0[0xC];
    Object_30 field_C;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x2C0];
    s32 field_3C8;
    u8 unknown_3CC[0xBD4];
    float field_FA0;
    float field_FA4;
    float field_FA8;
};
static_assert(sizeof(UnitWake) == 0xFAC);
struct Object_32 {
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
    float field_68;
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
    u8 unknown_98[0x58];
    u32 field_F0;
};
static_assert(sizeof(Object_32) == 0xF4);
struct Object_31 {
    u8 unknown_0[0x14];
    Object_32 field_14;
    u8 unknown_108[0x2C0];
    s32 field_3C8;
};
static_assert(sizeof(Object_31) == 0x3CC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0xAD0];
    Object_31 field_BD0;
    u8 unknown_F9C[0x4];
    float field_FA0;
    u8 unknown_FA4[0x4];
    float field_FA8;
};
static_assert(sizeof(EntityPose) == 0xFAC);
struct UnitInstance {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x468];
    Ref<Object_37> field_538;
    u8 unknown_53C[0x448];
    float field_984;
    u8 unknown_988[0x60];
    Ref<PointEffect> pointEffect_9E8;
    u8 unknown_9EC[0xC];
    float field_9F8;
    u8 unknown_9FC[0x658];
    u32 field_1054;
    u8 unknown_1058[0x8];
    u32 field_1060;
};
static_assert(sizeof(UnitInstance) == 0x1064);
struct Object_35 {
    double field_0;
    Vector3f field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    Vector3f field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
};
static_assert(sizeof(Object_35) == 0x38);
struct GameWorld {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameWorld) == 0x4);
struct Object_37 {
    u8 unknown_0[0xA0];
    float field_A0;
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x454];
    float field_500;
};
static_assert(sizeof(Object_37) == 0x504);
struct Object_38 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_38) == 0x2C);
#pragma pack(pop)
}
