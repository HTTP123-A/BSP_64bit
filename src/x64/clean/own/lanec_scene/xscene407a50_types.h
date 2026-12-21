// xscene407a50_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene407a50 {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct Object_3;
struct Object_4;
struct GunBarrelTable;
struct Object_7;
struct Object_8;
struct GunShotDecision;
struct ObserverLink;
struct Gun;
struct Node;
struct Object_12;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_18;
struct GunClass;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Model;
struct Object_28;
struct SceneNode;
struct Object_30;
struct LuaReader;
struct Object_31;
struct Object_33;
struct LuaObject;
struct Object_35;
struct CharacterString;
struct Logic_error_std;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_44;
struct Object_43;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct PointEffect;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct BotApproachTargetRef;
struct BotApproachLevelBomb;
struct Vector2f;
struct Object_56;
struct WeaponController;
struct Object_59;
struct Object_60;
struct Object_61;
struct Object_62;
struct Object_63;
struct ParticleManagerPointers;
struct Object_65;
struct BotStateLevelBombPrepare;
struct BotTaskLevelBomb;
struct Object_68;
struct Exception_std;
struct Object_70;
struct Object_71;
struct Object_72;
struct Object_73;
struct Object_74;
struct Object_75;
struct DYN;
struct Object_77;
struct Object_78;
struct Object_79;
struct Object_80;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct GunBarrelTable {
    Ref<Object_15> field_0;
};
static_assert(sizeof(GunBarrelTable) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct GunShotDecision {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GunShotDecision) == 0x4);
struct ObserverLink {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ObserverLink) == 0x4);
struct Gun {
    u32 table;
    u8 unknown_4[0xC];
    s32 icon;
    u8 unknown_14[0x10];
    s32 runtimeSensitivities;
    u8 unknown_28[0x8];
    Ref<Object_24> descriptor;
    u8 unknown_34[0x8];
    Ref<Object_80> parent;
    u8 unknown_40[0x8];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x8];
    s32 side;
    u8 unknown_58[0x1C];
    float localPose;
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
    float wantedHeight;
    float field_AC;
    float field_B0;
    u8 unknown_B4[0xC];
    Ref<Object_22> scene;
    u8 unknown_C4[0x4];
    u8 worldIsFresh;
    u8 unknown_C9[0x43];
    u8 inverseIsFresh;
    u8 unknown_10D[0x63];
    s32 stepYaw;
    u8 unknown_174[0x70];
    s32 field_1E4;
    u8 unknown_1E8[0x128];
    s32 field_310;
    u8 unknown_314[0x44];
    s32 field_358;
    u8 unknown_35C[0x4];
    Ref<Object_26> model;
    u8 unknown_364[0x44];
    GunBarrelTable field_3A8;
    s32 field_3AC;
    u8 unknown_3B0[0x8];
    float destroyed;
    Ref<Node> yawNode;
    s32 meshRoot;
    Ref<Node> node_3C4;
    Ref<Node> pitchNode;
    Ref<Node> effectParent;
    Object_7 carrier;
    s32 barrelsEnd;
    s32 field_3DC;
    Object_8 barrelEffects;
    Ref<Object_35> owner;
    Ref<GunClass> gunClass;
    u8 unknown_3F8[0x8];
    float throwA;
    float throwB;
    u8 unknown_408[0xC];
    Ref<Object_14> reloadTimers;
    s32 secondaryTimers;
    Ref<Object_33> shotOrder;
    u8 unknown_420[0x4];
    GunShotDecision allGuns;
    u8 unknown_428[0x14];
    float groupSize;
    float groupPlace;
    float field_444;
    float barrelCount;
    float torpedoRange;
    float field_450;
    float triggerHeld;
    ObserverLink field_458;
    u8 unknown_45C[0x20];
    Ref<PointEffect> continuousEffect;
};
static_assert(sizeof(Gun) == 0x480);
struct Node {
    s32 vtable;
};
static_assert(sizeof(Node) == 0x4);
struct Object_12 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_15 {
    u8 items_0[1];
    u8 unknown_1[0x7];
    u8 items_8[1];
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct GunClass {
    u8 unknown_0[0x38];
    s32 field_38;
    u8 unknown_3C[0x18];
    s32 field_54;
    u8 unknown_58[0x1C];
    Ref<Object_19> bulletRecords;
    s32 ammunitionCount;
    u8 unknown_7C[0x34];
    float recoilLimit;
    u8 unknown_B4[0x4];
    Object_18 barrelPlaces;
    u8 unknown_C0[0x8];
    s32 reloadEffectFactory;
};
static_assert(sizeof(GunClass) == 0xCC);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_21) == 0x1FE8);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x110];
    u8 field_110;
    u8 unknown_111[0x3];
};
static_assert(sizeof(Object_23) == 0x114);
struct Object_24 {
    u8 unknown_0[0x4A4];
    u8 movedChainMode;
    u8 unknown_4A5[0x3];
};
static_assert(sizeof(Object_24) == 0x4A8);
struct Object_25 {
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
static_assert(sizeof(Object_25) == 0x40);
struct Object_26 {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(Object_26) == 0x164);
struct Model {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Model) == 0x10);
struct Object_28 {
    Ref<Node> node_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_28) == 0x10);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_30 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_30) == 0x14);
struct LuaReader {
    u32 table;
};
static_assert(sizeof(LuaReader) == 0x4);
struct Object_31 {
    Ref<s32> field_0;
    LuaReader field_4;
    u8 unknown_8[0x4];
    Ref<LuaObject> luaObject_C;
    Ref<LuaObject> luaObject_10;
};
static_assert(sizeof(Object_31) == 0x14);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct LuaObject {
    u8 unknown_0[0x14];
    u32 owned;
};
static_assert(sizeof(LuaObject) == 0x18);
struct Object_35 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_35) == 0x58);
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
struct Object_38 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_38) == 0x10);
struct Object_39 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    s32 field_0;
    Ref<Object_41> field_4;
    Ref<Object_42> field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    Ref<Object_42> field_0;
    Ref<Object_41> field_4;
    Ref<Object_46> field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_42) == 0x8);
struct Object_44 {
    s32 field_0;
    Ref<Object_45> field_4;
    Ref<Object_48> field_8;
};
static_assert(sizeof(Object_44) == 0xC);
struct Object_43 {
    u8 unknown_0[0x394];
    u8 items_394[144];
    Object_40 field_424;
};
static_assert(sizeof(Object_43) == 0x430);
struct Object_45 {
    Ref<Object_48> field_0;
    Ref<Object_45> field_4;
    Ref<Object_46> field_8;
};
static_assert(sizeof(Object_45) == 0xC);
struct Object_46 {
    u8 unknown_0[0x3F4];
    Ref<Object_47> field_3F4;
};
static_assert(sizeof(Object_46) == 0x3F8);
struct Object_47 {
    u8 unknown_0[0x80];
    s32 field_80;
};
static_assert(sizeof(Object_47) == 0x84);
struct Object_48 {
    u8 unknown_0[0x4];
    Ref<Object_45> field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_50 {
    u8 unknown_0[0xC];
    Ref<Object_51> field_C;
};
static_assert(sizeof(Object_50) == 0x10);
struct Object_51 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_51) == 0x8);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct Object_53 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_53) == 0x8);
struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachLevelBomb {
    u8 unknown_0[0x4];
    Ref<WeaponController> rounds2c;
    u8 unknown_8[0x4];
    Ref<Object_59> fallTimeA4;
    u8 unknown_10[0x20];
    BotApproachTargetRef stepC8;
    u8 unknown_34[0x14];
    s32 field_48;
    u8 unknown_4C[0x28];
    float field_74;
    u8 unknown_78[0x2C];
    float field_A4;
    float field_A8;
    u8 unknown_AC[0x4];
    float field_B0;
    u8 unknown_B4[0x4];
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    u8 unknown_C8[0x4];
    u8 field_CC;
    u8 field_CD;
    u8 field_CE;
    u8 unknown_CF[0x1];
    float field_D0;
    float field_D4;
    float field_D8;
};
static_assert(sizeof(BotApproachLevelBomb) == 0xDC);
struct Vector2f {
    float field_0;
};
static_assert(sizeof(Vector2f) == 0x4);
struct Object_56 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Vector2f field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(Object_56) == 0x24);
struct WeaponController {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0xB18];
    s32 field_C20;
    u8 unknown_C24[0x1];
    u8 field_C25;
    u8 unknown_C26[0x2];
};
static_assert(sizeof(WeaponController) == 0xC28);
struct Object_59 {
    u8 unknown_0[0x369];
    u8 field_369;
    u8 unknown_36A[0x2E];
    float field_398;
    u8 unknown_39C[0x34];
    Ref<WeaponController> weaponController_3D0;
};
static_assert(sizeof(Object_59) == 0x3D4);
struct Object_60 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_60) == 0x8);
struct Object_61 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_61) == 0x8);
struct Object_62 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_62) == 0x20);
struct Object_63 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_63) == 0x1C);
struct ParticleManagerPointers {
    Ref<Object_65> field_0;
    s32 field_4;
};
static_assert(sizeof(ParticleManagerPointers) == 0x8);
struct Object_65 {
    s32 items_0[1];
    u32 field_4;
};
static_assert(sizeof(Object_65) == 0x8);
struct BotStateLevelBombPrepare {
    u8 unknown_0[0x98];
    float field_98;
    u8 unknown_9C[0x4];
    u8 field_A0;
    u8 unknown_A1[0x3];
};
static_assert(sizeof(BotStateLevelBombPrepare) == 0xA4);
struct BotTaskLevelBomb {
    u8 unknown_0[0x310];
    Ref<Object_68> field_310;
};
static_assert(sizeof(BotTaskLevelBomb) == 0x314);
struct Object_68 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_68) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_70 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_70) == 0x10);
struct Object_71 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_71) == 0xC);
struct Object_72 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_72) == 0x14);
struct Object_73 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_73) == 0x18);
struct Object_74 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_74) == 0x8);
struct Object_75 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x8];
    u8 field_1C;
    u8 field_1D;
    u8 unknown_1E[0x2];
};
static_assert(sizeof(Object_75) == 0x20);
struct DYN {
    u16 field_0;
    u16 field_2;
};
static_assert(sizeof(DYN) == 0x4);
struct Object_77 {
    u16 field_0;
    u16 field_2;
    u8 unknown_4[0xC];
    Ref<Object_77> field_10;
};
static_assert(sizeof(Object_77) == 0x14);
struct Object_78 {
    Ref<Object_79> items_0[1];
    u8 unknown_4[0x1FC];
    s32 field_200;
};
static_assert(sizeof(Object_78) == 0x204);
struct Object_79 {
    u16 field_0;
    u16 field_2;
    u8 unknown_4[0x8];
    Ref<Object_79> field_C;
    Ref<Object_79> field_10;
};
static_assert(sizeof(Object_79) == 0x14);
struct Object_80 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_80) == 0x4);
#pragma pack(pop)
}
