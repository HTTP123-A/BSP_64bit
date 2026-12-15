// xweapons815340_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons815340 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct SceneNode;
struct Node;
struct Object_5;
struct Object_6;
struct SubmarineUnit;
struct Math;
struct Vector3;
struct EntityPose;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct SessionMessage;
struct Object_21;
struct UnitVehicleBase;
struct ShipClass;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct ShipIndexedPointArray;
struct Object_32;
struct Object_33;
struct AvoidZoneManager;
struct Object_35;
struct Object_36;
struct TrafficRecord;
struct WeaponDirectorBase;
struct Object_39;
struct WeaponDirector;
struct Object_41;
struct ShipWeaponDirector;
struct Object_44;
struct Object_45;
struct WeaponHitAccuracyProfile;
struct Recon;

struct Object_1 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
};
static_assert(sizeof(Node) == 0x40);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    u32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct SubmarineUnit {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x430];
    Ref<Object_11> field_538;
};
static_assert(sizeof(SubmarineUnit) == 0x53C);
struct Math {
    s32 field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Math) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct EntityPose {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x6A];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x20C];
    Ref<Object_12> field_314;
    u8 unknown_318[0x154];
    float field_46C;
    u8 unknown_470[0x18];
    float field_488;
};
static_assert(sizeof(EntityPose) == 0x48C);
struct Object_11 {
    u8 unknown_0[0xA0];
    float field_A0;
    u8 unknown_A4[0x4CC];
    s32 field_570;
};
static_assert(sizeof(Object_11) == 0x574);
struct Object_12 {
    u8 unknown_0[0xE4];
    float field_E4;
};
static_assert(sizeof(Object_12) == 0xE8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_17> field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_17> field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct SessionMessage {
    u8 unknown_0[0x1C];
    u16 direction;
    u16 field_1E;
    u8 unknown_20[0xA0];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct UnitVehicleBase {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitVehicleBase) == 0x4);
struct ShipClass {
    u8 unknown_0[0x570];
    s32 field_570;
    u8 unknown_574[0x218];
    s32 field_78C;
    s32 field_790;
};
static_assert(sizeof(ShipClass) == 0x794);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    float field_0;
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    float field_0;
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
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
static_assert(sizeof(Object_29) == 0x40);
struct Object_30 {
    u8 unknown_0[0x4];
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
static_assert(sizeof(Object_30) == 0x40);
struct ShipIndexedPointArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShipIndexedPointArray) == 0xC);
struct Object_32 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_32) == 0x10);
struct Object_33 {
    float field_0;
    float field_4;
    float field_8;
    s32 field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AvoidZoneManager) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_36 {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(Object_36) == 0x50);
struct TrafficRecord {
    u8 unknown_0[0x4C];
    s32 field_4C;
};
static_assert(sizeof(TrafficRecord) == 0x50);
struct WeaponDirectorBase {
    u8 unknown_0[0x34];
    Ref<Object_39> field_34;
    u8 unknown_38[0x200];
    s32 field_238;
};
static_assert(sizeof(WeaponDirectorBase) == 0x23C);
struct Object_39 {
    u8 unknown_0[0x54];
    Ref<Recon> recon_54;
};
static_assert(sizeof(Object_39) == 0x58);
struct WeaponDirector {
    u8 unknown_0[0x220];
    u8 field_220;
    u8 field_221;
    u8 field_222;
    u8 field_223;
    u8 unknown_224[0x14];
    s32 field_238;
    u8 field_23C;
    u8 unknown_23D[0x3];
};
static_assert(sizeof(WeaponDirector) == 0x240);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct ShipWeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShipWeaponDirector) == 0x4);
struct Object_44 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    float field_0;
    u32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct WeaponHitAccuracyProfile {
    s32 smallTargetSize;
    s32 largeTargetSize[1];
    Object_44 smallTargetAccuracy;
    u8 unknown_10[0x1C];
    s32 items_2C[1];
    Object_45 largeTargetAccuracy;
};
static_assert(sizeof(WeaponHitAccuracyProfile) == 0x38);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
#pragma pack(pop)
}
