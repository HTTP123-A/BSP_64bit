// xmenu5a6ad0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5a6ad0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct HudMap;
struct Matrix;
struct Object_6;
struct Unit;
struct SizedStoragePool;
struct Node;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct GuiCurve;
struct Object_15;
struct Material;
struct Object_17;
struct Object_18;
struct Object_19;
struct MeshObject;
struct World;
struct Recon;
struct EntityPose;
struct Object_24;
struct Object_25;
struct Object_26;
struct MSVC;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_35;
struct Object_36;
struct Object_37;
struct HudMapIcon;
struct GuiWidget;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct PowerUpManager;
struct GuiIcon;
struct PowerUp;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct GeneratedModel;
struct Object_57;
struct Object_58;
struct HudMapScreen;
struct Object_60;
struct Object_61;
struct Object_62;
struct Object_63;
struct Object_64;
struct Object_65;
struct Object_66;
struct Object_67;
struct Object_68;
struct Object_70;
struct Objective;
struct Object_71;
struct Object_72;
struct Object_73;
struct Object_74;
struct Object_75;
struct ObjectiveEntry;
struct Object_77;
struct Object_78;
struct Object_79;
struct Object_80;
struct Object_81;
struct Object_82;
struct Transform;
struct Object_84;
struct Object_85;
struct Object_86;
struct Object_87;
struct Object_88;
struct Object_89;
struct Object_90;
struct Object_91;
struct Object_92;
struct Object_93;
struct Object_94;
struct Object_95;
struct SceneNode;
struct Object_97;
struct SzurkeNyil;
struct Object_99;
struct SupportSite;
struct VehicleClass;
struct Object_102;

struct Object_2 {
    u8 unknown_0[0x4];
    u32 field_4;
    Ref<Node> node_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Ref<Ref<Object_53>>> field_4;
    Ref<Object_54> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct HudMap {
    u32 table;
    Ref<Unit> unit_4;
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
    Ref<Node> node_C;
    Ref<Object_18> field_10;
    Ref<s32> field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 field_28;
    u8 field_29;
    u8 field_2A;
    u8 field_2B;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    u8 unknown_2F[0x1];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    float field_3C;
    float field_40;
    float field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    u8 unknown_70[0xC];
    s32 field_7C;
    s32 field_80;
    s32 field_84;
    u8 unknown_88[0x4];
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    u8 unknown_98[0x4];
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    u8 unknown_A8[0x4];
    s32 field_AC;
    s32 field_B0;
    s32 field_B4;
    u8 unknown_B8[0x4];
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    u8 unknown_C8[0x4];
    s32 field_CC;
    s32 field_D0;
    s32 field_D4;
    u8 unknown_D8[0x4];
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    Object_2 field_E8;
    s32 field_F4;
    u8 unknown_F8[0x20];
    s32 field_118;
    u8 unknown_11C[0x8];
    Ref<Node> node_124;
    Ref<Node> node_128;
    Ref<Node> node_12C;
    Ref<Node> node_130;
    Ref<Material> material_134;
    Ref<Material> material_138;
    Ref<Material> material_13C;
    char field_140;
    u8 unknown_141[0x43];
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    u8 unknown_190[0x4];
    s32 field_194;
    s32 field_198;
    s32 field_19C;
    u8 unknown_1A0[0x314];
    Object_3 field_4B4;
    u32 field_4C4;
};
static_assert(sizeof(HudMap) == 0x4C8);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_6 {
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
static_assert(sizeof(Object_6) == 0x40);
struct Unit {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x4];
    Ref<Unit> nextPart;
    Ref<Unit> firstChild;
    u8 unknown_4C[0x8];
    s32 side;
    u8 unknown_58[0x4];
    u8 inWorld;
    u8 gone;
    u8 removed;
    u8 unknown_5F[0x1];
    u8 dying;
    u8 unknown_61[0x13];
    Matrix local;
    u8 unknown_B4[0x10];
    u32 classId;
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
    Object_6 worldAxes;
    u8 inverseIsFresh;
    u8 unknown_10D[0x177];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x148];
    Ref<Unit> planes;
    u8 unknown_3D4[0x164];
    Ref<Object_12> unitClass;
    u8 unknown_53C[0x234];
    s32 stock;
};
static_assert(sizeof(Unit) == 0x774);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Node {
    u8 unknown_0[0x1];
    SizedStoragePool field_1;
    u8 unknown_5[0x3];
    s32 bounds;
    Ref<Node> key;
    u8 unknown_10[0x24];
    Ref<Node> firstChild;
};
static_assert(sizeof(Node) == 0x38);
struct Object_10 {
    u8 unknown_0[0x54];
    Ref<Object_11> field_54;
    u8 unknown_58[0x8];
    Ref<Object_68> field_60;
};
static_assert(sizeof(Object_10) == 0x64);
struct Object_11 {
    u8 unknown_0[0x130];
    Ref<Node> node_130[194];
    Ref<Node> node_438[21];
    s32 field_48C;
};
static_assert(sizeof(Object_11) == 0x490);
struct Object_12 {
    u8 unknown_0[0xC8];
    s32 field_C8;
    u8 unknown_CC[0xB0];
    s32 field_17C;
    u8 unknown_180[0x688];
    u8 field_808;
    u8 unknown_809[0x3];
};
static_assert(sizeof(Object_12) == 0x80C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct GuiCurve {
    u8 unknown_0[0xC];
    s32 position;
};
static_assert(sizeof(GuiCurve) == 0x10);
struct Object_15 {
    u8 field_0;
};
static_assert(sizeof(Object_15) == 0x1);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    u8 field_0;
};
static_assert(sizeof(Object_19) == 0x1);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct World {
    u8 unknown_0[0x61F];
    u8 field_61F;
    u8 unknown_620[0x12AC];
    Ref<Object_97> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xDC];
    Ref<Object_85> field_19CC;
    u8 unknown_19D0[0x7D4];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(World) == 0x21A8);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
struct EntityPose {
    u8 unknown_0[0xCC];
    Object_6 world;
};
static_assert(sizeof(EntityPose) == 0x10C);
struct Object_24 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_24) == 0x18);
struct Object_25 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    u8 unknown_38[0x514];
    float field_54C;
    float field_550;
    u8 unknown_554[0x78];
    float field_5CC;
};
static_assert(sizeof(Object_25) == 0x5D0);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct MSVC {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(MSVC) == 0x10);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    Ref<Object_99> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u32 field_0;
    u8 field_4;
    u8 unknown_5[0x3];
    u32 field_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    Ref<Node> node_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    Ref<HudMap> hudMap_0;
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
    Ref<Object_41> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_35) == 0x10);
struct Object_36 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct Object_37 {
    u8 unknown_0[0x4];
    Ref<Ref<PowerUp>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct HudMapIcon {
    u8 unknown_0[0x4];
    Ref<Object_48> field_4;
    u8 unknown_8[0x30];
    u32 field_38;
    u8 unknown_3C[0x4];
    float field_40;
    float field_44;
    u8 unknown_48[0x40];
    Object_35 field_88;
    Object_36 field_98;
    u8 unknown_A4[0x14];
    u32 field_B8;
    u8 unknown_BC[0xC];
    Object_35 field_C8;
    u8 unknown_D8[0x78];
    u32 field_150;
    Ref<Ref<PowerUp>> field_154;
    s32 field_158;
    u8 unknown_15C[0x4];
    u32 field_160;
    u8 unknown_164[0xC];
    u32 field_170;
    u8 unknown_174[0xC];
    u32 field_180;
    Ref<float> field_184;
    u8 unknown_188[0x8];
    Object_37 field_190;
};
static_assert(sizeof(HudMapIcon) == 0x19C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_39 {
    Ref<GuiIcon> guiIcon_0;
    Ref<HudMapIcon> hudMapIcon_4;
    Ref<Object_40> field_8;
    u8 unknown_C[0x4];
    u32 field_10;
};
static_assert(sizeof(Object_39) == 0x14);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_44> field_4;
    Ref<Object_44> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_40) == 0x10);
struct Object_41 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct Object_44 {
    Ref<PowerUp> powerUp_0;
    u32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct PowerUpManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerUpManager) == 0x4);
struct GuiIcon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiIcon) == 0x4);
struct PowerUp {
    u8 unknown_0[0x4];
    Ref<Object_49> kind;
};
static_assert(sizeof(PowerUp) == 0x8);
struct Object_48 {
    u8 unknown_0[0x54];
    Ref<Recon> recon_54;
    u8 unknown_58[0x708];
    Ref<Object_51> field_760;
    u8 unknown_764[0x20];
    u32 field_784;
};
static_assert(sizeof(Object_48) == 0x788);
struct Object_49 {
    u8 unknown_0[0x34];
    u8 items_34[1];
    u8 unknown_35[0x3];
};
static_assert(sizeof(Object_49) == 0x38);
struct Object_50 {
    Ref<GuiWidget> guiWidget_0;
    s32 field_4;
};
static_assert(sizeof(Object_50) == 0x8);
struct Object_51 {
    u8 unknown_0[0x34];
    u8 items_34[56];
};
static_assert(sizeof(Object_51) == 0x6C);
struct Object_52 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_53) == 0x4);
struct Object_54 {
    u32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_54) == 0x8);
struct Object_55 {
    Ref<GeneratedModel> generatedModel_0;
    u8 unknown_4[0x4];
    char field_8;
    u8 unknown_9[0x3F];
};
static_assert(sizeof(Object_55) == 0x48);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_57 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_57) == 0x8);
struct Object_58 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
    u8 unknown_24[0x10];
    float field_34;
};
static_assert(sizeof(Object_58) == 0x38);
struct HudMapScreen {
    u8 unknown_0[0xC];
    Ref<Node> scene;
    u8 unknown_10[0x10];
    char field_20;
    u8 unknown_21[0x43];
    u32 unitObserver;
    u8 unknown_68[0x24];
    Ref<Object_84> field_8C;
    u8 unknown_90[0x420];
    s32 field_4B0;
    u8 unknown_4B4[0x4];
    Ref<Ref<Ref<SceneNode>>> field_4B8;
    s32 field_4BC;
    u8 unknown_4C0[0x4];
    u32 field_4C4;
    u8 unknown_4C8[0x4];
    Ref<Ref<SceneNode>> field_4CC;
    s32 field_4D0;
    u8 unknown_4D4[0x4];
    s32 field_4D8;
    u8 unknown_4DC[0x4];
    Ref<Ref<SceneNode>> field_4E0;
    s32 field_4E4;
    u8 unknown_4E8[0x4];
    s32 field_4EC;
    u8 unknown_4F0[0x4];
    Node field_4F4;
    u8 unknown_52C[0x10];
    s32 selectedUnit;
    float selectedValue;
    u8 unknown_544[0x38];
    u32 field_57C;
    Ref<Ref<Object_79>> field_580;
    s32 field_584;
    u8 unknown_588[0x4];
    float field_58C;
    float field_590;
    float field_594;
    u8 field_598;
    u8 unknown_599[0x3];
    Ref<Objective> objective_59C;
    u8 unknown_5A0[0x4];
    s32 field_5A4;
    s32 field_5A8;
    float field_5AC;
    u8 unknown_5B0[0x34];
    float field_5E4;
    u8 unknown_5E8[0x18];
    Node field_600;
};
static_assert(sizeof(HudMapScreen) == 0x638);
struct Object_60 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_60) == 0xC);
struct Object_61 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    Ref<GuiIcon> guiIcon_0;
    Ref<HudMapIcon> hudMapIcon_4;
    Ref<void> field_8;
    Ref<Object_63> field_C;
    u32 field_10;
    Ref<Object_63> field_14;
    s32 field_18;
    u32 field_1C;
    Ref<Object_65> field_20;
    s32 field_24;
    u32 field_28;
    Ref<Object_64> field_2C;
    s32 field_30;
    u32 field_34;
};
static_assert(sizeof(Object_62) == 0x38);
struct Object_63 {
    Ref<Object_63> field_0;
    Ref<Object_63> field_4;
    Ref<Object_63> field_8;
    u16 field_C;
    u8 unknown_E[0x3];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_63) == 0x14);
struct Object_64 {
    Ref<Object_64> field_0;
    Ref<Object_64> field_4;
    Ref<SupportSite> supportSite_8;
};
static_assert(sizeof(Object_64) == 0xC);
struct Object_65 {
    Ref<Object_65> field_0;
    Ref<Object_65> field_4;
    Ref<VehicleClass> vehicleClass_8;
};
static_assert(sizeof(Object_65) == 0xC);
struct Object_66 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    Ref<Objective> objective_10;
    float field_14;
    float field_18;
    float field_1C;
    u32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_66) == 0x28);
struct Object_67 {
    u8 unknown_0[0x4];
    Ref<Object_72> field_4;
    u8 unknown_8[0x4];
    Object_6 field_C;
    Object_6 field_4C;
    s32 field_8C;
    Matrix field_90;
    u32 field_D0;
    u8 unknown_D4[0x3C];
    u32 field_110;
};
static_assert(sizeof(Object_67) == 0x114);
struct Object_68 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x4E];
    Ref<Ref<Objective>> field_54;
    u8 unknown_58[0x8];
    s32 field_60;
    u8 field_64;
    u8 unknown_65[0x3];
};
static_assert(sizeof(Object_68) == 0x68);
struct Object_70 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_70) == 0x8);
struct Objective {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x13];
    s32 field_18;
    u8 unknown_1C[0x4];
    Object_70 field_20;
};
static_assert(sizeof(Objective) == 0x28);
struct Object_71 {
    u8 unknown_0[0x4];
    Ref<Object_72> field_4;
};
static_assert(sizeof(Object_71) == 0x8);
struct Object_72 {
    Ref<Object_72> field_0;
    u8 unknown_4[0x4];
    Ref<Objective> objective_8;
};
static_assert(sizeof(Object_72) == 0xC);
struct Object_73 {
    u8 unknown_0[0x1A8];
    s32 field_1A8;
    s32 field_1AC;
    s32 field_1B0;
    s32 field_1B4;
};
static_assert(sizeof(Object_73) == 0x1B8);
struct Object_74 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_74) == 0x4);
struct Object_75 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_75) == 0xC);
struct ObjectiveEntry {
    Ref<Object_74> unit;
    float place;
    float point;
    float field_C;
    u8 unknown_10[0x4];
    u8 field_14;
    u8 field_15;
    u8 unknown_16[0x2];
    s32 field_18;
    Ref<Object_74> field_1C;
    float field_20;
    float field_24;
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x13];
    float field_40;
};
static_assert(sizeof(ObjectiveEntry) == 0x44);
struct Object_77 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_77) == 0x10);
struct Object_78 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
};
static_assert(sizeof(Object_78) == 0x60);
struct Object_79 {
    u8 unknown_0[0x8];
    Ref<Ref<Object_82>> field_8;
    u8 unknown_C[0xC];
    Ref<Object_80> field_18;
    Ref<Object_81> field_1C;
    Vec3 field_20;
    u8 field_2C;
    u8 unknown_2D[0x3];
    float field_30;
};
static_assert(sizeof(Object_79) == 0x34);
struct Object_80 {
    u8 unknown_0[0x4];
    Ref<Object_78> field_4;
    u8 unknown_8[0x34];
    float field_3C;
};
static_assert(sizeof(Object_80) == 0x40);
struct Object_81 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_81) == 0x4);
struct Object_82 {
    u8 unknown_0[0x34];
    s32 field_34;
};
static_assert(sizeof(Object_82) == 0x38);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x3];
};
static_assert(sizeof(Transform) == 0x60);
struct Object_84 {
    u8 unknown_0[0x4C];
    Ref<Node> node_4C;
};
static_assert(sizeof(Object_84) == 0x50);
struct Object_85 {
    u8 unknown_0[0x16C];
    Ref<Object_86> field_16C;
};
static_assert(sizeof(Object_85) == 0x170);
struct Object_86 {
    u8 unknown_0[0x4];
    Ref<Object_86> field_4;
    Ref<Unit> unit_8;
};
static_assert(sizeof(Object_86) == 0xC);
struct Object_87 {
    u8 unknown_0[0x4];
    Ref<Object_87> field_4;
    Ref<Object_88> field_8;
};
static_assert(sizeof(Object_87) == 0xC);
struct Object_88 {
    u8 unknown_0[0x4];
    Ref<Unit> unit_4;
};
static_assert(sizeof(Object_88) == 0x8);
struct Object_89 {
    u8 unknown_0[0x4];
    Ref<Object_89> field_4;
    Ref<Object_90> field_8;
};
static_assert(sizeof(Object_89) == 0xC);
struct Object_90 {
    u8 unknown_0[0x4];
    Ref<Object_91> field_4;
};
static_assert(sizeof(Object_90) == 0x8);
struct Object_91 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_91) == 0x64);
struct Object_92 {
    u8 unknown_0[0x4];
    Ref<Object_92> field_4;
    Ref<Object_93> field_8;
};
static_assert(sizeof(Object_92) == 0xC);
struct Object_93 {
    u8 unknown_0[0x4];
    Ref<Object_91> field_4;
};
static_assert(sizeof(Object_93) == 0x8);
struct Object_94 {
    u8 unknown_0[0x4];
    Ref<Object_94> field_4;
    Ref<Object_95> field_8;
};
static_assert(sizeof(Object_94) == 0xC);
struct Object_95 {
    u8 unknown_0[0x4];
    Ref<Object_91> field_4;
};
static_assert(sizeof(Object_95) == 0x8);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_97 {
    u8 unknown_0[0x28];
    Ref<Recon> recon_28;
    u8 unknown_2C[0x4];
    Ref<Object_102> field_30;
};
static_assert(sizeof(Object_97) == 0x34);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct Object_99 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_99) == 0x4);
struct SupportSite {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SupportSite) == 0x4);
struct VehicleClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleClass) == 0x4);
struct Object_102 {
    u8 unknown_0[0xDDC];
    Ref<Object_89> field_DDC;
    u8 unknown_DE0[0x8];
    Ref<Object_92> field_DE8;
    u8 unknown_DEC[0x8];
    Ref<Object_94> field_DF4;
    u8 unknown_DF8[0x14];
    Ref<Object_87> field_E0C;
};
static_assert(sizeof(Object_102) == 0xE10);
#pragma pack(pop)
}
