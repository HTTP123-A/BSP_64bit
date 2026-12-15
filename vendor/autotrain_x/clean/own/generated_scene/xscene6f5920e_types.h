// xscene6f5920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene6f5920e {
#pragma pack(push, 1)
struct Matrix;
struct FixedStepCallback;
struct CommandBuildingPowerupBinding;
struct CriticalSection;
struct GarrisonVector;
struct PointerVector;
struct CommandBuilding;
struct Object_8;
struct Object_10;
struct Object_9;
struct VehicleClass;
struct Unit;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct SessionMessage;
struct Object_19;
struct Object_20;
struct GameplayModifiers;
struct EntityPose;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct MultiLobbyOptionRegistry;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_39;
struct ElevatorPlatform;
struct Observer;
struct Object_41;
struct DummyTarget;
struct UnitList;
struct Object_43;
struct Object_45;
struct DummyTargetClass;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct SizedStoragePool;
struct MissionScoring;
struct Object_54;
struct Object_55;
struct WarningManager;

struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct FixedStepCallback {
    s32 prev;
};
static_assert(sizeof(FixedStepCallback) == 0x4);
struct CommandBuildingPowerupBinding {
    s32 field_0;
};
static_assert(sizeof(CommandBuildingPowerupBinding) == 0x4);
struct CriticalSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CriticalSection) == 0x4);
struct GarrisonVector {
    s32 field_0;
};
static_assert(sizeof(GarrisonVector) == 0x4);
struct PointerVector {
    Ref<Ref<Object_28>> field_0;
};
static_assert(sizeof(PointerVector) == 0x4);
struct CommandBuilding {
    u32 table;
    u8 unknown_4[0xC];
    s32 byte20;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x14];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x14];
    Ref<Object_9> field_54;
    u8 unknown_58[0x4];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x13];
    Matrix field_74;
    u8 unknown_78[0x50];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 field_10C;
    u8 unknown_10D[0x63];
    s32 field_170;
    u8 unknown_174[0xC];
    s32 field_180;
    u8 unknown_184[0x4];
    s32 field_188;
    u8 unknown_18C[0x58];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    FixedStepCallback field_310;
    u8 unknown_314[0x78];
    s32 field_38C;
    u8 unknown_390[0x1A8];
    Ref<Object_8> field_538;
    u8 unknown_53C[0x1F0];
    s32 field_72C;
    u8 unknown_730[0x28];
    CommandBuildingPowerupBinding field_758;
    u8 unknown_75C[0x8];
    CriticalSection field_764;
    u8 unknown_768[0x10];
    GarrisonVector field_778;
    u8 unknown_77C[0x8];
    u32 field_784;
    u8 unknown_788[0x8];
    u8 field_790;
    u8 unknown_791[0x3];
    Ref<s32> field_794;
    s32 field_798;
    u8 unknown_79C[0x4];
    Ref<Object_9> captureRange;
    s32 field_7A4;
    float field_7A8;
    s32 field_7AC;
    u8 unknown_7B0[0x8];
    Ref<Object_9> field_7B8;
    u8 unknown_7BC[0x20];
    PointerVector field_7DC;
    s32 field_7E0;
    u8 unknown_7E4[0x9A4];
    u8 field_1188;
    u8 unknown_1189[0x83];
    s32 field_120C;
};
static_assert(sizeof(CommandBuilding) == 0x1210);
struct Object_8 {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x790];
    float field_804;
    u8 unknown_808[0x8];
    s32 field_810;
};
static_assert(sizeof(Object_8) == 0x814);
struct Object_10 {
    Ref<Object_35> field_0;
    Ref<Object_36> field_4;
    Ref<Object_34> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_9 {
    u8 unknown_0[0x18D0];
    Object_10 field_18D0;
    u8 unknown_18E4[0xE8];
    Ref<Object_19> field_19CC;
    u8 unknown_19D0[0x614];
    s32 field_1FE4;
    u8 unknown_1FE8[0x1B8];
    Ref<MissionScoring> missionScoring_21A0;
};
static_assert(sizeof(Object_9) == 0x21A4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Unit {
    u8 unknown_0[0x354];
    Ref<VehicleClass> vehicleClass_354;
};
static_assert(sizeof(Unit) == 0x358);
struct Object_13 {
    Ref<Object_9> items_0[3];
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    Ref<Object_9> items_0[1];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_14) == 0x20);
struct Object_15 {
    u8 items_0[1];
    s32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 items_0[1];
    s32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 items_0[1];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    float field_20;
    float field_24;
};
static_assert(sizeof(Object_17) == 0x28);
struct SessionMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u16 name;
    u8 field_1A;
    u8 unknown_1B[0x1];
    float direction;
    s32 entries;
    s32 field_24;
    s32 field_28;
    s32 position;
    u8 unknown_30[0x10];
    u16 field_40;
    u8 field_42;
    u8 unknown_43[0x1];
    float field_44;
    s32 field_48;
    s32 field_4C;
    u32 field_50;
    u8 unknown_54[0x3C];
    u32 field_90;
};
static_assert(sizeof(SessionMessage) == 0x94);
struct Object_19 {
    u8 unknown_0[0x64];
    Ref<Object_20> field_64;
};
static_assert(sizeof(Object_19) == 0x68);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<CommandBuilding> commandBuilding_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct GameplayModifiers {
    u8 unknown_0[0x100];
    s32 field_100;
    u8 unknown_104[0x8];
    s32 field_10C;
};
static_assert(sizeof(GameplayModifiers) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_23 {
    u8 unknown_0[0xAC];
    Ref<CommandBuilding> commandBuilding_AC;
};
static_assert(sizeof(Object_23) == 0xB0);
struct Object_24 {
    u8 unknown_0[0xAC];
    Ref<Object_25> field_AC;
};
static_assert(sizeof(Object_24) == 0xB0);
struct Object_25 {
    u8 unknown_0[0x180];
    u32 field_180;
};
static_assert(sizeof(Object_25) == 0x184);
struct Object_26 {
    u8 unknown_0[0x314];
    Ref<Object_30> field_314;
};
static_assert(sizeof(Object_26) == 0x318);
struct Object_27 {
    u8 unknown_0[0xAC];
    s32 field_AC;
};
static_assert(sizeof(Object_27) == 0xB0);
struct Object_28 {
    u8 unknown_0[0x54];
    s32 field_54;
    u8 unknown_58[0x2BC];
    Ref<Object_31> field_314;
    u8 unknown_318[0x1A0];
    u32 field_4B8;
};
static_assert(sizeof(Object_28) == 0x4BC);
struct Object_29 {
    u8 unknown_0[0xAC];
    Ref<Object_54> field_AC;
};
static_assert(sizeof(Object_29) == 0xB0);
struct Object_30 {
    u8 unknown_0[0xD8];
    float field_D8;
};
static_assert(sizeof(Object_30) == 0xDC);
struct Object_31 {
    u8 unknown_0[0xD8];
    float field_D8;
};
static_assert(sizeof(Object_31) == 0xDC);
struct MultiLobbyOptionRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiLobbyOptionRegistry) == 0x4);
struct Object_33 {
    u8 unknown_0[0xC0];
    float field_C0;
};
static_assert(sizeof(Object_33) == 0xC4);
struct Object_34 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_34) == 0x2C);
struct Object_35 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_35) == 0x2C);
struct Object_36 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_36) == 0x2C);
struct Object_37 {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 field_9;
    u8 field_A;
    u8 unknown_B[0x1D];
    s32 field_28;
};
static_assert(sizeof(Object_37) == 0x2C);
struct Object_39 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_39) == 0x18);
struct ElevatorPlatform {
    u8 unknown_0[0x8];
    Ref<Object_55> field_8;
    u8 unknown_C[0xC];
    float field_18;
    float field_1C;
    Object_39 field_20;
    u8 unknown_38[0xC];
    float field_44;
    float field_48;
    float field_4C;
    s32 field_50;
    Ref<Object_41> field_54;
};
static_assert(sizeof(ElevatorPlatform) == 0x58);
struct Observer {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x8A2];
    s32 field_900;
};
static_assert(sizeof(Observer) == 0x904);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct DummyTarget {
    u8 unknown_0[0x30];
    Ref<Object_43> field_30;
};
static_assert(sizeof(DummyTarget) == 0x34);
struct UnitList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitList) == 0x4);
struct Object_43 {
    u8 unknown_0[0x234];
    UnitList field_234;
    Ref<Object_45> field_238;
    u8 unknown_23C[0x4];
    UnitList field_240;
    Ref<Object_45> field_244;
};
static_assert(sizeof(Object_43) == 0x248);
struct Object_45 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
    Ref<DummyTarget> dummyTarget_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct DummyTargetClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DummyTargetClass) == 0x4);
struct Object_47 {
    u8 unknown_0[0x314];
    Ref<DummyTargetClass> dummyTargetClass_314;
};
static_assert(sizeof(Object_47) == 0x318);
struct Object_48 {
    u8 items_0[1];
    u8 unknown_1[0x3];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u16 field_10;
    u8 field_12;
    u8 unknown_13[0x1];
};
static_assert(sizeof(Object_48) == 0x14);
struct Object_49 {
    u16 field_0;
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    Ref<s32> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MissionScoring {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionScoring) == 0x4);
struct Object_54 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_54) == 0x4);
struct Object_55 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_55) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
