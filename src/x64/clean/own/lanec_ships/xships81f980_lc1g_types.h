// xships81f980_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships81f980_lc1g {
#pragma pack(push, 1)
struct Matrix;
struct UnitRepairZoneSlot;
struct UnitOrderRing;
struct HelmCommand;
struct UnitPoseHistoryRing;
struct LeakManager;
struct ShipUnit;
struct Object_9;
struct LuaReader;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct WeaponDirector;
struct Object_16;
struct ScenePropertyBag;
struct Object_18;
struct Object_19;
struct EntityPose;
struct GeomMeshElement;
struct Object_21;
struct Object_23;
struct UnitController;
struct Model;

struct Matrix {
    u8 unknown_0[0x20];
    float forward;
    u8 unknown_24[0x4];
    float field_28;
};
static_assert(sizeof(Matrix) == 0x2C);
struct UnitRepairZoneSlot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitRepairZoneSlot) == 0x4);
struct UnitOrderRing {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitOrderRing) == 0x4);
struct HelmCommand {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HelmCommand) == 0x4);
struct UnitPoseHistoryRing {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPoseHistoryRing) == 0x4);
struct LeakManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LeakManager) == 0x4);
struct ShipUnit {
    u8 unknown_0[0x30];
    s32 field_30;
    u8 unknown_34[0x8];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_A0[0x20];
    Ref<Object_14> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_F8[0x4];
    u32 field_FC;
    u8 unknown_100[0xC];
    u8 field_10C;
    u8 unknown_10D[0x253];
    Ref<Object_18> field_360;
    u8 unknown_364[0x1D4];
    Ref<Object_12> field_538;
    u8 unknown_53C[0x1F0];
    UnitRepairZoneSlot field_72C;
    u8 unknown_730[0x8];
    Ref<WeaponDirector> weaponDirector_738;
    u8 unknown_73C[0xEC];
    u32 field_828;
    u8 unknown_82C[0xC];
    UnitOrderRing field_838;
    u8 unknown_83C[0x164];
    HelmCommand field_9A0;
    u8 unknown_9A4[0x1C];
    String field_9C0;
    float field_9C8;
    float field_9CC;
    u8 unknown_9D0[0x8];
    u32 field_9D8;
    u32 field_9DC;
    u8 unknown_9E0[0x4];
    u32 field_9E4;
    u8 unknown_9E8[0x10];
    float field_9F8;
    float field_9FC;
    u8 unknown_A00[0x68];
    float field_A68;
    float field_A6C;
    float field_A70;
    u8 field_A74;
    u8 unknown_A75[0x3];
    float field_A78;
    float field_A7C;
    float field_A80;
    u8 field_A84;
    u8 unknown_A85[0x3];
    float field_A88;
    float field_A8C;
    float field_A90;
    u8 field_A94;
    u8 unknown_A95[0x13B];
    UnitPoseHistoryRing field_BD0;
    u8 unknown_BD4[0x14];
    String field_BE8;
    u8 unknown_BF0[0x3A8];
    String field_F98;
    u8 unknown_FA0[0x78];
    Ref<UnitController> unitController_1018;
    u8 unknown_101C[0x20];
    float field_103C;
    float field_1040;
    float field_1044;
    float field_1048;
    String field_104C;
    u8 unknown_1054[0x80];
    LeakManager field_10D4;
    u8 unknown_10D8[0x58];
    String field_1130;
    u8 unknown_1138[0x14];
    String field_114C;
    u8 unknown_1154[0x8];
    s32 field_115C;
    String field_1160;
};
static_assert(sizeof(ShipUnit) == 0x1168);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct LuaReader {
    float vtable;
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_10 {
    float field_0;
    LuaReader field_4;
    float field_8;
    s32 field_C;
    float field_10;
    u8 unknown_14[0x4];
    String field_18;
    u8 unknown_20[0x4];
    LuaReader field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_10) == 0x30);
struct Object_12 {
    u8 unknown_0[0x50];
    Ref<Object_13> field_50;
    u8 unknown_54[0x74C];
    s32 field_7A0;
};
static_assert(sizeof(Object_12) == 0x7A4);
struct Object_13 {
    u8 unknown_0[0x28];
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    u8 unknown_38[0x4];
    float field_3C;
};
static_assert(sizeof(Object_13) == 0x40);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x120];
    s32 field_120;
    s32 field_124;
};
static_assert(sizeof(ScenePropertyBag) == 0x128);
struct Object_18 {
    u8 unknown_0[0x160];
    Ref<Object_19> field_160;
};
static_assert(sizeof(Object_18) == 0x164);
struct Object_19 {
    u8 unknown_0[0xC];
    Ref<Model> model_C;
    u8 unknown_10[0x2C];
    Object_9 field_3C;
};
static_assert(sizeof(Object_19) == 0x50);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct GeomMeshElement {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeomMeshElement) == 0x4);
struct Object_21 {
    u8 items_0[1];
};
static_assert(sizeof(Object_21) == 0x1);
struct Object_23 {
    u8 unknown_0[0xC];
    Ref<Object_21> field_C;
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
struct Model {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Model) == 0x4);
#pragma pack(pop)
}
