// xships937c90_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships937c90_lc1g {
#pragma pack(push, 1)
struct DynShapeDescVector;
struct GameResource;
struct Object_6;
struct Object_2;
struct Object_7;
struct UnitController;
struct Object_8;
struct EntityPose;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Model;
struct Object_17;
struct SceneNode;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Dyn;
struct Object_30;
struct Node;

struct DynShapeDescVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DynShapeDescVector) == 0x4);
struct GameResource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameResource) == 0x4);
struct Object_6 {
    float field_0;
    float field_4;
    s32 field_8;
    u32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    s32 field_18;
    u32 field_1C;
    Ref<Ref<SceneNode>> field_20;
    Ref<Object_23> field_24;
    s32 field_28;
    DynShapeDescVector field_2C;
    Ref<Object_26> field_30;
    s32 field_34;
    s32 field_38;
    u8 unknown_3C[0x4];
    Ref<Object_17> field_40;
    s32 field_44;
    s32 field_48;
    u32 field_4C;
    Ref<s32> field_50;
    Ref<Object_23> field_54;
    s32 field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    u8 unknown_78[0x4];
    Ref<Object_22> field_7C;
    s32 field_80;
    s32 field_84;
    s32 field_88;
    Ref<void> field_8C;
    Ref<Object_15> field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    GameResource field_A4;
    s32 field_A8;
    Ref<Object_25> field_AC;
    s32 field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    u32 field_D0;
    Ref<Ref<SceneNode>> field_D4;
    s32 field_D8;
    u8 unknown_DC[0x4];
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    u8 field_F4;
    u8 unknown_F5[0x3];
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    float field_114;
    float field_118;
    float field_11C;
    float field_120;
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    float field_138;
    float field_13C;
    float field_140;
    float field_144;
    float field_148;
    float field_14C;
    s32 field_150;
    float field_154;
    float field_158;
    float field_15C;
    float field_160;
    Ref<void> field_164;
    Ref<EntityPose> entityPose_168;
    Ref<s32> field_16C;
    u32 field_170;
    u32 field_174;
    u8 unknown_178[0x4];
    float field_17C;
    float field_180;
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    Object_6 field_194;
    s32 field_1A4;
    Ref<char> sizedStoragePool_1A8;
    float field_1AC;
    float field_1B0;
    float field_1B4;
    float field_1B8;
    float field_1BC;
    float field_1C0;
    float field_1C4;
    float field_1C8;
    float field_1CC;
    float field_1D0;
    float field_1D4;
    float field_1D8;
};
static_assert(sizeof(Object_2) == 0x1DC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct UnitController {
    u8 unknown_0[0x4];
    Object_2 forceStaging;
    u8 unknown_1E0[0x12C];
    Object_7 field_30C;
    u8 unknown_318[0x18];
    s32 field_330;
    s32 field_334;
    u8 unknown_338[0x14];
    u8 items_34C[1];
    u8 unknown_34D[0x23];
    s32 field_370;
    s32 field_374;
    u8 unknown_378[0x18];
    float field_390;
};
static_assert(sizeof(UnitController) == 0x394);
struct Object_8 {
    u8 field_0;
};
static_assert(sizeof(Object_8) == 0x1);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x290];
    Ref<Object_21> field_360;
    u8 unknown_364[0x140];
    Ref<Node> node_4A4;
    u8 unknown_4A8[0x90];
    Ref<Object_10> field_538;
};
static_assert(sizeof(EntityPose) == 0x53C);
struct Object_10 {
    u8 unknown_0[0x48];
    float field_48;
    u8 unknown_4C[0x64];
    float field_B0;
    u8 unknown_B4[0x45C];
    float field_510;
    float field_514;
    u8 unknown_518[0x14];
    Ref<Object_11> field_52C;
    s32 field_530;
    u8 unknown_534[0x2D4];
    u8 field_808;
    u8 unknown_809[0x3];
};
static_assert(sizeof(Object_10) == 0x80C);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x500];
    u8 items_500[56];
};
static_assert(sizeof(Object_12) == 0x538);
struct Object_13 {
    float items_0[1];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Model {
    u8 unknown_0[0xC];
    s32 field_C;
    u8 unknown_10[0x3C];
    u32 field_4C;
    Ref<Object_15> field_50;
    Ref<Object_15> field_54;
};
static_assert(sizeof(Model) == 0x58);
struct Object_17 {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_17) == 0x8);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_19 {
    u8 items_0[4];
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x160];
    Ref<Model> model_160;
};
static_assert(sizeof(Object_21) == 0x164);
struct Object_22 {
    u8 unknown_0[0x8];
    u8 items_8[1];
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0xC];
    char field_C;
    u8 unknown_D[0x7];
    Vec3 field_14;
};
static_assert(sizeof(Object_24) == 0x20);
struct Object_25 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 items_0[1];
    u8 unknown_1[0x3B];
    u8 items_3C[1];
    u8 unknown_3D[0x3];
};
static_assert(sizeof(Object_26) == 0x40);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x14];
    float field_14;
};
static_assert(sizeof(Object_28) == 0x18);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct Object_30 {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
};
static_assert(sizeof(Object_30) == 0x1C);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
#pragma pack(pop)
}
