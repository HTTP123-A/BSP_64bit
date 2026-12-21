// xships747ba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships747ba0e {
#pragma pack(push, 1)
struct CharacterString;
struct Logic_error_std;
struct DynShapeDescVector48;
struct Bad_alloc_std;
struct Matrix;
struct LandFort;
struct Object_7;
struct ScenePropertyBag;
struct Object_9;
struct ModelGroups;
struct Object_11;
struct Object_12;
struct UnitGunneryAi;
struct Object_14;
struct Object_15;
struct EntityPose;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct StationaryProp;
struct Object_25;
struct Node;
struct Dyn;
struct Object_28;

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
struct DynShapeDescVector48 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<UnitGunneryAi> unitGunneryAi_10;
    Ref<Object_18> field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    Ref<LandFort> landFort_20;
    u8 field_24;
    u8 unknown_25[0x3];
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
    u32 field_80;
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
    s32 field_94;
    Ref<LandFort> landFort_98;
    Ref<s32> field_9C;
    u32 field_A0;
    u32 field_A4;
    float field_A8;
    float field_AC;
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
};
static_assert(sizeof(DynShapeDescVector48) == 0xF0);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct LandFort {
    u32 table;
    u8 unknown_4[0x2C];
    Ref<Object_15> field_30;
    u8 unknown_34[0x8];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x8];
    Ref<Object_11> field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
    u8 unknown_5C[0x18];
    Matrix field_74;
    u8 unknown_78[0x48];
    Ref<Object_7> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Matrix field_CC;
    u8 unknown_D0[0x3C];
    u8 field_10C;
    u8 unknown_10D[0x203];
    u32 field_310;
    u8 unknown_314[0x4C];
    Ref<ModelGroups> modelGroups_360;
    u8 unknown_364[0x140];
    Ref<Node> node_4A4;
    u8 unknown_4A8[0x234];
    Ref<Object_14> field_6DC;
    u8 unknown_6E0[0x74];
    s32 field_754;
};
static_assert(sizeof(LandFort) == 0x758);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0xC4];
    u8 field_C4;
    u8 unknown_C5[0x3];
};
static_assert(sizeof(ScenePropertyBag) == 0xC8);
struct Object_9 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct ModelGroups {
    u8 unknown_0[0x160];
    Ref<Object_17> field_160;
};
static_assert(sizeof(ModelGroups) == 0x164);
struct Object_11 {
    u8 unknown_0[0x44];
    Ref<Object_11> field_44;
};
static_assert(sizeof(Object_11) == 0x48);
struct Object_12 {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
    u8 unknown_1C[0x1FC8];
    s32 field_1FE4;
};
static_assert(sizeof(Object_12) == 0x1FE8);
struct UnitGunneryAi {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGunneryAi) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4A4];
    u8 movedChainMode;
    u8 unknown_4A5[0x3];
};
static_assert(sizeof(Object_15) == 0x4A8);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
    u8 unknown_D0[0x300];
    Ref<Object_28> field_3D0;
};
static_assert(sizeof(EntityPose) == 0x3D4);
struct Object_17 {
    u8 unknown_0[0x4C];
    UnitGunneryAi field_4C;
    Ref<Object_18> field_50;
};
static_assert(sizeof(Object_17) == 0x54);
struct Object_18 {
    s32 field_0;
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x54];
    Ref<Object_18> field_54;
};
static_assert(sizeof(Object_19) == 0x58);
struct Object_20 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_21) == 0x18);
struct Object_22 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct StationaryProp {
    s32 field_0;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x9C];
    s32 field_C4;
    u8 unknown_C8[0xA8];
    float field_170;
    s32 field_174;
    u8 unknown_178[0xC];
    s32 field_184;
    u8 unknown_188[0x14];
    s32 field_19C;
    u8 unknown_1A0[0x4];
    u8 field_1A4;
    u8 unknown_1A5[0x3];
};
static_assert(sizeof(StationaryProp) == 0x1A8);
struct Object_25 {
    Ref<StationaryProp> stationaryProp_0;
    Ref<StationaryProp> stationaryProp_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
