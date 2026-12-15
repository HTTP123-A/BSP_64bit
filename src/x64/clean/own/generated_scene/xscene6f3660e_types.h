// xscene6f3660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene6f3660e {
#pragma pack(push, 1)
struct SpawnSpec;
struct CommandBuildingPowerupBinding;
struct Object_4;
struct PointerVector;
struct CommandBuilding;
struct Object_6;
struct Observer;
struct Recon;
struct Object_9;
struct GameSingleton;
struct Object_11;
struct ScenePropertyBagRef;
struct Object_13;
struct MissionEntity;
struct FrontEndManager;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct AvoidZoneManager;
struct Object_23;
struct Object_24;
struct Matrix;
struct EntityPose;
struct Object_27;
struct Object_29;
struct Object_28;
struct GarrisonVector;
struct GarrisonEntry;
struct Object_33;
struct Object_34;
struct Object_35;
struct EntityHandleTable;
struct FixedStepCallback;
struct VehicleClass;
struct ScenePropertyBag;
struct Object_40;
struct Manager21D0;
struct NarrativeList;
struct InGameHudRootScreen;
struct HudWeaponGroupScreen;
struct LimboScreen;
struct WarningManager;

struct SpawnSpec {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<VehicleClass> vehicleClass_C;
    u8 unknown_10[0x4];
    Ref<Observer> observer_14;
    u16 field_18;
    u8 unknown_1A[0xE];
    s32 field_28;
    u8 unknown_2C[0x2C];
    Ref<Object_34> field_58;
    Ref<GameSingleton> gameSingleton_5C;
    s32 field_60;
};
static_assert(sizeof(SpawnSpec) == 0x64);
struct CommandBuildingPowerupBinding {
    s32 field_0;
};
static_assert(sizeof(CommandBuildingPowerupBinding) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct PointerVector {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PointerVector) == 0x8);
struct CommandBuilding {
    u32 table;
    u8 unknown_4[0xC];
    s32 byte20;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x2C];
    Ref<Recon> recon_54;
    Ref<Recon> recon_58;
    u8 unknown_5C[0x68];
    s32 field_C4;
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x68];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x60];
    s32 field_1E4;
    u8 unknown_1E8[0xC8];
    SpawnSpec field_2B0;
    u8 unknown_314[0x54];
    float field_368;
    float field_36C;
    u8 unknown_370[0x1C];
    s32 field_38C;
    u8 unknown_390[0x198];
    Ref<GameSingleton> gameSingleton_528;
    u8 unknown_52C[0xC];
    Ref<Object_16> field_538;
    u8 unknown_53C[0x1F0];
    s32 field_72C;
    u8 unknown_730[0x28];
    CommandBuildingPowerupBinding field_758;
    u8 unknown_75C[0x8];
    Ref<Object_18> field_764;
    s32 field_768;
    u8 unknown_76C[0x4];
    Ref<GameSingleton> gameSingleton_770;
    float field_774;
    Ref<Object_6> field_778;
    s32 field_77C;
    s32 field_780;
    Object_4 field_784;
    u8 field_790;
    u8 unknown_791[0x3];
    Ref<AvoidZoneManager> avoidZoneManager_794;
    Ref<AvoidZoneManager> avoidZoneManager_798;
    s32 field_79C;
    u8 unknown_7A0[0x8];
    float field_7A8;
    u8 unknown_7AC[0x4];
    Ref<Recon> recon_7B0;
    u32 field_7B4;
    u8 unknown_7B8[0x4];
    float field_7BC;
    float field_7C0;
    u8 unknown_7C4[0x10];
    u8 field_7D4;
    u8 unknown_7D5[0x3];
    float field_7D8;
    PointerVector field_7DC;
    s32 field_7E4;
};
static_assert(sizeof(CommandBuilding) == 0x7E8);
struct Object_6 {
    u8 items_0[1];
    u8 unknown_1[0x13];
    u8 items_14[100];
};
static_assert(sizeof(Object_6) == 0x78);
struct Observer {
    u8 unknown_0[0xC0];
    s32 field_C0;
    u8 unknown_C4[0x658];
    Ref<CommandBuilding> commandBuilding_71C;
};
static_assert(sizeof(Observer) == 0x720);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct Object_9 {
    u8 unknown_0[0x14];
    Ref<MissionEntity> missionEntity_14;
    u8 unknown_18[0x40];
    Ref<ScenePropertyBag> scenePropertyBag_58;
    s32 field_5C;
};
static_assert(sizeof(Object_9) == 0x60);
struct GameSingleton {
    u16 items_0[1];
    u8 unknown_2[0x2];
};
static_assert(sizeof(GameSingleton) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct ScenePropertyBagRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBagRef) == 0x4);
struct Object_13 {
    u8 unknown_0[0x18CC];
    Ref<Object_40> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x7];
    s32 field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1E8];
    Ref<Manager21D0> manager21D0_21D0;
    u8 unknown_21D4[0x14];
    Ref<NarrativeList> narrativeList_21E8;
};
static_assert(sizeof(Object_13) == 0x21EC);
struct MissionEntity {
    s32 field_0;
};
static_assert(sizeof(MissionEntity) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0x4];
    Ref<InGameHudRootScreen> screens;
    u8 unknown_44[0xC];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
    u8 unknown_54[0x94];
    Ref<LimboScreen> limboScreen_E8;
};
static_assert(sizeof(FrontEndManager) == 0xEC);
struct Object_16 {
    u8 unknown_0[0x48];
    float field_48;
    float field_4C;
    u8 unknown_50[0x140];
    float field_190;
};
static_assert(sizeof(Object_16) == 0x194);
struct Object_17 {
    u8 unknown_0[0x4];
    float items_4[1];
    u8 unknown_8[0x10];
    float items_18[1];
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_18) == 0x1C);
struct Object_19 {
    Ref<Object_19> field_0;
    u8 unknown_4[0x4];
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct AvoidZoneManager {
    s32 vtable;
    float criticalSection;
    float groupSlots;
};
static_assert(sizeof(AvoidZoneManager) == 0xC);
struct Object_23 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x8];
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
};
static_assert(sizeof(Object_24) == 0x20);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0x3C];
    s32 parent;
    u8 unknown_40[0x34];
    Matrix local;
    u8 unknown_78[0x50];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(EntityPose) == 0x110);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_29 {
    u8 field_0;
    s32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_28 {
    u8 unknown_0[0x3];
    u8 items_3[5];
    String field_8;
};
static_assert(sizeof(Object_28) == 0x10);
struct GarrisonVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(GarrisonVector) == 0xC);
struct GarrisonEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GarrisonEntry) == 0x4);
struct Object_33 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    u8 unknown_18[0x40];
    s32 field_58;
};
static_assert(sizeof(Object_33) == 0x5C);
struct Object_34 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_34) == 0x4);
struct Object_35 {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0xB];
    Ref<GameSingleton> gameSingleton_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_35) == 0x28);
struct EntityHandleTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityHandleTable) == 0x4);
struct FixedStepCallback {
    s32 prev;
};
static_assert(sizeof(FixedStepCallback) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_40 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
};
static_assert(sizeof(Object_40) == 0x2C);
struct Manager21D0 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Manager21D0) == 0x4);
struct NarrativeList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NarrativeList) == 0x4);
struct InGameHudRootScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRootScreen) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
struct LimboScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LimboScreen) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
