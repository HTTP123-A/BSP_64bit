// xsave7e0d20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xsave7e0d20e {
#pragma pack(push, 1)
struct PlaneTimedFlag;
struct PlaneLerpPair;
struct PlaneStateBlock;
struct Object_4;
struct Object_5;
struct ArchiveWriterRef;
struct PilotBotSettings;
struct Object_8;
struct PlaneSquadron;
struct Object_10;
struct Object_11;
struct Object_12;
struct ProfileCheckpointMap;
struct Object_14;
struct Object_15;
struct ProfileBonusRecord;
struct CharacterString;
struct Logic_error_std;
struct ProfileBonusVector;
struct PlayerProfile;
struct LuaObject;
struct Object_23;
struct Object_24;
struct Object_26;
struct ReconDetectionSet;
struct Object_27;
struct VehicleClass;

struct PlaneTimedFlag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneTimedFlag) == 0x4);
struct PlaneLerpPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneLerpPair) == 0x4);
struct PlaneStateBlock {
    u8 unknown_0[0x14];
    u8 field_14;
    u8 unknown_15[0xF];
    PlaneTimedFlag field_24;
    u8 unknown_28[0x8];
    s32 field_30;
    u8 unknown_34[0xC];
    s32 field_40;
    u8 unknown_44[0x4];
    PlaneLerpPair field_48;
    u8 unknown_4C[0x28];
    PlaneLerpPair field_74;
    u8 unknown_78[0x28];
    PlaneLerpPair field_A0;
    u8 unknown_A4[0x28];
    PlaneLerpPair field_CC;
};
static_assert(sizeof(PlaneStateBlock) == 0xD0);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct ArchiveWriterRef {
    s32 field_0;
    s32 field_4;
    Ref<Object_4> field_8;
};
static_assert(sizeof(ArchiveWriterRef) == 0xC);
struct PilotBotSettings {
    u8 unknown_0[0x18];
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u8 unknown_28[0x5];
    u32 field_2D;
    u32 field_31;
    u8 unknown_35[0x3];
};
static_assert(sizeof(PilotBotSettings) == 0x38);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct PlaneSquadron {
    u8 unknown_0[0x34C];
    Ref<Object_11> field_34C;
    Ref<Object_12> field_350;
    u8 unknown_354[0x8];
    Ref<VehicleClass> vehicleClass_35C;
    u8 unknown_360[0x1];
    u8 field_361;
    u8 unknown_362[0xE];
    s32 field_370;
    s32 field_374;
    u8 field_378;
    u8 unknown_379[0x3];
    u8 items_37C[53];
    u8 unknown_3B1[0xB];
    s32 field_3BC;
    u8 unknown_3C0[0x8];
    s32 field_3C8;
    s32 field_3CC;
    s32 carrier;
    u8 unknown_3D4[0x10];
    s32 field_3E4;
    u8 unknown_3E8[0x1C];
    s32 field_404;
    u8 field_408;
    u8 unknown_409[0x3];
    s32 field_40C;
    s32 field_410;
};
static_assert(sizeof(PlaneSquadron) == 0x414);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_11) == 0x18);
struct Object_12 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct ProfileCheckpointMap {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(ProfileCheckpointMap) == 0x8);
struct Object_14 {
    Ref<ProfileCheckpointMap> profileCheckpointMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<ProfileCheckpointMap> profileCheckpointMap_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct ProfileBonusRecord {
    s32 field_0;
    s32 field_4;
    String field_8;
    String field_10;
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(ProfileBonusRecord) == 0x20);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct ProfileBonusVector {
    u8 unknown_0[0x4];
    Ref<ProfileBonusRecord> profileBonusRecord_4;
    Ref<ProfileBonusRecord> profileBonusRecord_8;
    s32 field_C;
};
static_assert(sizeof(ProfileBonusVector) == 0x10);
struct PlayerProfile {
    u8 unknown_0[0x94];
    ProfileCheckpointMap field_94;
};
static_assert(sizeof(PlayerProfile) == 0x9C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_23 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    Ref<ProfileBonusVector> profileBonusVector_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_26 {
    u8 field_0;
    u8 unknown_1[0x33];
    u32 field_34;
};
static_assert(sizeof(Object_26) == 0x38);
struct ReconDetectionSet {
    u8 unknown_0[0x14];
    Object_26 field_14;
};
static_assert(sizeof(ReconDetectionSet) == 0x4C);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
#pragma pack(pop)
}
