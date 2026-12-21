// xships822c20f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships822c20f {
#pragma pack(push, 1)
struct Matrix;
struct UnitOrderRing;
struct Object_4;
struct LiveEffectReferences;
struct RetainedReference;
struct LeakManager;
struct Object_8;
struct UnitInstance;
struct EntityPath;
struct PointEffect;
struct Object_14;
struct Object_15;
struct Object_16;
struct WeaponDirectorStateMessage;
struct Object_12;
struct Object_18;
struct Object_17;
struct Object_19;
struct ScenePropertyBag;
struct Object_21;
struct Object_23;
struct UnitController;
struct Object_24;
struct Object_25;
struct Object_27;
struct Object_26;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_35;
struct Object_34;
struct Object_36;
struct Object_37;
struct GameplayModifiers;
struct EntityPose;
struct Object_40;
struct UnitTraffic;
struct PartNamedRecord;

struct Matrix {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x18];
    float forward;
    float field_24;
    float field_28;
    u8 unknown_2C[0x20];
    Ref<Object_19> field_4C;
    float field_50;
    u8 field_54;
    u8 unknown_55[0x3];
};
static_assert(sizeof(Matrix) == 0x58);
struct UnitOrderRing {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitOrderRing) == 0x4);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LiveEffectReferences {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LiveEffectReferences) == 0x4);
struct RetainedReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RetainedReference) == 0x4);
struct LeakManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LeakManager) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_37> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct UnitInstance {
    u32 table;
    u8 unknown_4[0x2C];
    Ref<Object_32> field_30;
    u8 unknown_34[0x8];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x18];
    s32 field_58;
    u8 unknown_5C[0x1];
    u8 field_5D;
    u8 unknown_5E[0x16];
    Matrix field_74;
    Matrix field_CC;
    u8 unknown_124[0x1EC];
    Ref<Object_33> field_310;
    u8 unknown_314[0x40];
    Ref<Object_17> modelClass;
    u8 unknown_358[0x8];
    Ref<Object_25> groups;
    u8 unknown_364[0x140];
    s32 field_4A4;
    u8 unknown_4A8[0x90];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_538;
    u8 unknown_53C[0x1FC];
    Ref<Object_31> field_738;
    Ref<Object_30> field_73C;
    Ref<Object_29> field_740;
    u8 unknown_744[0xF4];
    UnitOrderRing field_838;
    u8 unknown_83C[0x144];
    float field_980;
    u8 unknown_984[0x3C];
    float field_9C0;
    u8 field_9C4;
    u8 unknown_9C5[0x13];
    float field_9D8;
    float field_9DC;
    float field_9E0;
    u8 field_9E4;
    u8 field_9E5;
    u8 unknown_9E6[0x2];
    s32 field_9E8;
    s32 field_9EC;
    Ref<PointEffect> pointEffect_9F0;
    Ref<PointEffect> pointEffect_9F4;
    u8 unknown_9F8[0x8];
    Object_4 field_A00;
    u8 unknown_A08[0xC];
    LiveEffectReferences field_A14;
    s32 partCount;
    u8 unknown_A1C[0x188];
    Ref<PointEffect> pointEffect_BA4;
    Ref<PointEffect> pointEffect_BA8;
    Ref<PointEffect> pointEffect_BAC;
    Ref<PointEffect> pointEffect_BB0;
    RetainedReference field_BB4;
    RetainedReference field_BB8;
    RetainedReference field_BBC;
    RetainedReference field_BC0;
    float field_BC4;
    u8 unknown_BC8[0x450];
    Ref<UnitController> unitController_1018;
    u8 unknown_101C[0x30];
    s32 field_104C;
    u8 unknown_1050[0x4];
    float field_1054;
    float field_1058;
    float field_105C;
    float field_1060;
    float field_1064;
    float field_1068;
    u8 unknown_106C[0x4C];
    u32 field_10B8;
    u8 unknown_10BC[0xC];
    Ref<UnitInstance> unitInstance_10C8;
    s32 field_10CC;
    u8 unknown_10D0[0x4];
    LeakManager field_10D4;
    u8 unknown_10D8[0x3C];
    u32 field_1114;
    u8 unknown_1118[0x18];
    s32 field_1130;
    s32 field_1134;
    s32 field_1138;
    s32 field_113C;
    s32 field_1140;
    s32 field_1144;
    s32 field_1148;
    float field_114C;
    u8 unknown_1150[0x8];
    float field_1158;
    s32 field_115C;
    float field_1160;
    float field_1164;
    float field_1168;
    float field_116C;
    s32 field_1170;
    u8 field_1174;
    u8 unknown_1175[0x3];
    Object_8 field_1178;
};
static_assert(sizeof(UnitInstance) == 0x1188);
struct EntityPath {
    u32 table;
    Ref<WeaponDirectorStateMessage> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(EntityPath) == 0x10);
struct PointEffect {
    float field_0;
    float field_4;
    u8 unknown_8[0x3];
    u8 field_B;
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_14 {
    s32 field_0;
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    u8 unknown_C[0x24];
    u32 field_30;
};
static_assert(sizeof(Object_15) == 0x34);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Object_34> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct WeaponDirectorStateMessage {
    float field_0;
    Object_14 field_4;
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
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 field_44;
    u8 field_45;
    u8 field_46;
    u8 field_47;
    float field_48;
    float field_4C;
    u8 unknown_50[0x50];
    float field_A0;
    u8 unknown_A4[0x44];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_E8;
    u8 unknown_EC[0x10];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_FC;
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_100;
    u8 unknown_104[0x4];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_108;
    u8 unknown_10C[0x3C];
    Object_15 field_148;
    u8 unknown_17C[0x384];
    float field_500;
    u8 unknown_504[0x90];
    float field_594;
    float field_598;
    float field_59C;
    float field_5A0;
    float field_5A4;
    float field_5A8;
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_5AC;
    u8 unknown_5B0[0x30];
    float field_5E0;
    float field_5E4;
    float field_5E8;
    u8 unknown_5EC[0x44];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_630;
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_634;
    u8 unknown_638[0x24];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_65C;
    s32 field_660;
    u32 field_664;
    u8 unknown_668[0xC];
    Ref<WeaponDirectorStateMessage> weaponDirectorStateMessage_674;
    s32 field_678;
    s32 field_67C;
    u8 unknown_680[0x4C];
    Object_16 field_6CC;
    s32 field_6D4;
    u8 unknown_6D8[0x8];
    s32 field_6E0;
    s32 field_6E4;
    u8 unknown_6E8[0x18];
    s32 field_700;
    s32 field_704;
    u8 unknown_708[0x12E4];
    s32 field_19EC;
    u8 unknown_19F0[0xC];
    s32 field_19FC;
    u8 unknown_1A00[0x7D0];
    Ref<UnitTraffic> unitTraffic_21D0;
};
static_assert(sizeof(WeaponDirectorStateMessage) == 0x21D4);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 field_10;
    u8 unknown_11[0x7];
    u32 field_18;
    WeaponDirectorStateMessage field_1C;
};
static_assert(sizeof(Object_12) == 0x21F0);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_17 {
    u8 unknown_0[0x18];
    Object_18 field_18;
};
static_assert(sizeof(Object_17) == 0x24);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0xB8];
    s32 field_B8;
    u8 unknown_BC[0x8];
    u8 field_C4;
    u8 unknown_C5[0x4B];
    s32 field_110;
    u8 unknown_114[0x8];
    u8 field_11C;
    u8 unknown_11D[0xB];
    s32 field_128;
};
static_assert(sizeof(ScenePropertyBag) == 0x12C);
struct Object_21 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_23 {
    u8 unknown_0[0x20];
    u32 field_20;
};
static_assert(sizeof(Object_23) == 0x24);
struct UnitController {
    u8 unknown_0[0x9C];
    Object_23 field_9C;
};
static_assert(sizeof(UnitController) == 0xC0);
struct Object_24 {
    u8 unknown_0[0x408];
    float field_408;
    u8 unknown_40C[0x60];
    float field_46C;
};
static_assert(sizeof(Object_24) == 0x470);
struct Object_25 {
    u8 unknown_0[0x160];
    Ref<Object_26> field_160;
};
static_assert(sizeof(Object_25) == 0x164);
struct Object_27 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x15C];
    Ref<Object_36> field_170;
};
static_assert(sizeof(Object_27) == 0x174);
struct Object_26 {
    u8 unknown_0[0x7C];
    Object_27 field_7C;
};
static_assert(sizeof(Object_26) == 0x1F0);
struct Object_28 {
    Ref<PartNamedRecord> partNamedRecord_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_28) == 0xC);
struct Object_29 {
    u8 unknown_0[0x11];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_29) == 0x14);
struct Object_30 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Object_30) == 0x24);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4A4];
    u8 movedChainMode;
    u8 unknown_4A5[0x3];
};
static_assert(sizeof(Object_32) == 0x4A8);
struct Object_33 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_33) == 0x10);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_34 {
    u8 items_0[1];
};
static_assert(sizeof(Object_34) == 0x1);
struct Object_36 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct GameplayModifiers {
    u8 unknown_0[0xB8];
    s32 field_B8;
};
static_assert(sizeof(GameplayModifiers) == 0xBC);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_40 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct UnitTraffic {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitTraffic) == 0x4);
struct PartNamedRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PartNamedRecord) == 0x4);
#pragma pack(pop)
}
