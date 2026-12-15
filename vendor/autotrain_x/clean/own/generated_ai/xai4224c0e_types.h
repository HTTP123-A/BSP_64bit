// xai4224c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai4224c0e {
#pragma pack(push, 1)
struct AvoidZoneSegmentList;
struct Geometry;
struct Object_4;
struct Length_error_std;
struct AvoidZoneManager;
struct AvoidZoneGroup;
struct Object_7;
struct Object_8;
struct Object_9;
struct Vector2f;
struct Object_10;
struct Object_12;
struct AvoidZone;
struct Object_14;
struct Object_16;
struct AvoidZoneDraftScratch;
struct Object_18;
struct AvoidZoneRegistry;
struct Object_19;
struct Object_21;
struct Object_20;
struct DYN;
struct Object_22;
struct Object_24;
struct CharacterString;
struct PolygonPartition;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct TerrainGridLayer;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_43;
struct CountedRecord;
struct WeaponHitAccuracy;
struct GameplayTuningSettings;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct GameplaySettings;
struct Object_52;
struct Object_54;
struct Object_53;
struct TargetObserver;
struct Observer;
struct Dyn;

struct AvoidZoneSegmentList {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(AvoidZoneSegmentList) == 0x8);
struct Geometry {
    float field_0;
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_29> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct AvoidZoneManager {
    u8 unknown_0[0x4];
    Ref<Object_12> criticalSection;
    u8 unknown_8[0x54];
    Object_4 field_5C;
    Length_error_std field_6C;
};
static_assert(sizeof(AvoidZoneManager) == 0x74);
struct AvoidZoneGroup {
    u8 unknown_0[0x4];
    Ref<Object_27> colour;
    s32 names;
    u8 unknown_C[0x4];
    s32 field_10;
};
static_assert(sizeof(AvoidZoneGroup) == 0x14);
struct Object_7 {
    float field_0;
    float field_4;
    u8 unknown_8[0x8];
    float field_10;
    float field_14;
    u8 unknown_18[0x8];
    float field_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Vector2f {
    float field_0;
};
static_assert(sizeof(Vector2f) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    Vector2f field_8;
    float field_C;
    float field_10;
    float field_14;
    s32 field_18;
    Ref<Object_12> field_1C;
    Geometry field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_12 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_12) == 0x1C);
struct AvoidZone {
    Ref<Ref<Object_7>> corners;
    s32 count;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(AvoidZone) == 0x10);
struct Object_14 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct AvoidZoneDraftScratch {
    u8 unknown_0[0x10];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x8];
    Object_16 field_44;
    u8 unknown_54[0x4];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(AvoidZoneDraftScratch) == 0x64);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct AvoidZoneRegistry {
    s32 vtable;
    Object_18 field_4;
};
static_assert(sizeof(AvoidZoneRegistry) == 0x10);
struct Object_19 {
    Ref<Object_19> field_0;
    Ref<Object_39> field_4;
    Ref<Object_20> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    float field_4;
    s32 field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0x4];
    Object_21 field_18;
};
static_assert(sizeof(Object_20) == 0x24);
struct DYN {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DYN) == 0x4);
struct Object_22 {
    s32 field_0;
    u32 field_4;
    Ref<Object_30> field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    float field_18;
    s32 field_1C;
    float field_20;
    u32 field_24;
    Ref<u32> field_28;
    s32 field_2C;
    s32 field_30;
    u32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    Ref<Object_27> field_44;
    s32 field_48;
    Ref<AvoidZoneManager> avoidZoneManager_4C;
    DYN field_50;
    u8 unknown_54[0x4];
    Ref<AvoidZoneGroup> avoidZoneGroup_58;
    s32 field_5C;
    u8 field_60;
    u8 unknown_61[0x3];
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
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    u32 field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    s32 field_D0;
    s32 field_D4;
    Ref<s32> field_D8;
    u32 field_DC;
    s32 field_E0;
};
static_assert(sizeof(Object_22) == 0xE4);
struct Object_24 {
    float field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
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
};
static_assert(sizeof(Object_24) == 0x48);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct PolygonPartition {
    u8 unknown_0[0x68];
    u32 field_68;
};
static_assert(sizeof(PolygonPartition) == 0x6C);
struct Object_27 {
    Ref<Object_28> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<s32> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_32>> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Object_35 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
    u8 unknown_1C[0x19B0];
    Ref<Object_48> field_19CC;
};
static_assert(sizeof(Object_36) == 0x19D0);
struct Object_37 {
    Ref<TerrainGridLayer> terrainGridLayer_0;
    Ref<AvoidZoneRegistry> avoidZoneRegistry_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct TerrainGridLayer {
    s32 vtable;
    u8 unknown_4[0x18];
    s32 gridFirst;
    s32 gridLast;
    s32 gridEnd;
};
static_assert(sizeof(TerrainGridLayer) == 0x28);
struct Object_39 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_39>> field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct Object_41 {
    Ref<TerrainGridLayer> terrainGridLayer_0;
    Ref<AvoidZoneRegistry> avoidZoneRegistry_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_43 {
    u8 unknown_0[0x4];
    Ref<CountedRecord> countedRecord_4;
    Ref<CountedRecord> countedRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct CountedRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CountedRecord) == 0x4);
struct WeaponHitAccuracy {
    u8 unknown_0[0x58];
    u32 field_58;
};
static_assert(sizeof(WeaponHitAccuracy) == 0x5C);
struct GameplayTuningSettings {
    s32 field_0;
    u8 unknown_4[0x1DC];
    s32 field_1E0;
    s32 field_1E4;
    s32 field_1E8;
    u8 unknown_1EC[0x54];
    WeaponHitAccuracy field_240;
    u8 unknown_29C[0x108];
    s32 field_3A4;
    s32 field_3A8;
    u8 unknown_3AC[0x3C];
    s32 field_3E8;
    s32 field_3EC;
    s32 field_3F0;
    u8 unknown_3F4[0x1A4];
    float dofparamsDist;
    float dofparamsRange1;
    float dofparamsRange2;
    float dofparamsMinAmount;
    float dofparamsMaxAmount;
    float torpedoHitLifeTime;
    float torpedoHitUpthrust;
    float torpedoHitUpDist;
    float torpedoHitMassRatio;
    u8 unknown_5BC[0xA8];
    s32 field_664;
    s32 field_668;
    s32 field_66C;
    u8 unknown_670[0x4];
    s32 field_674;
    s32 field_678;
    s32 field_67C;
    u8 unknown_680[0x8];
    u8 flagNeedFlag;
    u8 unknown_689[0x3];
    float flagWindPowerMin;
    float flagWindPowerMax;
    float flagWindPowerChange;
    float flagWindDirChange;
    float flagWindDirMin;
    float flagWindDirMax;
    u8 unknown_6A4[0x8];
    float flagDtMul;
    float flagDtStep;
    s32 flagNumIteration;
    s32 field_6B8;
    s32 field_6BC;
    s32 field_6C0;
    u8 unknown_6C4[0x68];
    u32 field_72C;
    u8 unknown_730[0x10];
    s32 field_740;
    s32 field_744;
    s32 field_748;
};
static_assert(sizeof(GameplayTuningSettings) == 0x74C);
struct Object_47 {
    float field_0;
    Ref<AvoidZoneManager> avoidZoneManager_4;
    float field_8;
    Ref<Object_53> field_C;
    u32 field_10;
    Ref<Object_53> field_14;
    Ref<Object_53> field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_47) == 0x20);
struct Object_48 {
    u8 unknown_0[0x370];
    Ref<Object_49> field_370;
};
static_assert(sizeof(Object_48) == 0x374);
struct Object_49 {
    u8 unknown_0[0x4];
    Ref<Object_49> field_4;
    Ref<Object_50> field_8;
};
static_assert(sizeof(Object_49) == 0xC);
struct Object_50 {
    u8 unknown_0[0x154];
    s32 field_154;
    s32 field_158;
};
static_assert(sizeof(Object_50) == 0x15C);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_52 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    s32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    u8 unknown_2C[0x4];
    s32 field_30;
    u8 unknown_34[0x4];
    s32 field_38;
    u8 unknown_3C[0x4];
    s32 field_40;
    u8 unknown_44[0x18];
    s32 field_5C;
};
static_assert(sizeof(Object_52) == 0x60);
struct Object_54 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_53 {
    Object_54 items_0[1];
    u32 field_8;
};
static_assert(sizeof(Object_53) == 0xC);
struct TargetObserver {
    s32 vtable;
    u8 unknown_4[0x10];
    Ref<Observer> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
#pragma pack(pop)
}
