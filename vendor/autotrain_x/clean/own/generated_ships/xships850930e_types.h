// xships850930e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships850930e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct StationaryProp;
struct DynShapeDescVector48;
struct UnitPartInstance;
struct ModelGroups;
struct Object_8;
struct Object_9;
struct ScenePropertyBag;
struct Object_11;
struct Object_12;
struct Object_13;
struct Node;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Dyn;
struct DecalList;

struct Object_1 {
    s32 field_0;
    Ref<Object_2> field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    Ref<Object_2> field_0;
    Ref<Object_2> field_4;
    Ref<Object_2> field_8;
    u8 unknown_C[0x8];
    Ref<Object_3> field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct StationaryProp {
    u8 unknown_0[0x3C];
    Ref<Object_8> field_3C;
    u8 unknown_40[0x8];
    Ref<Object_12> field_48;
    u8 unknown_4C[0x28];
    u32 field_74;
    u8 unknown_78[0x48];
    Ref<Object_9> field_C0;
    u8 unknown_C4[0x4];
    u8 field_C8;
    u8 unknown_C9[0x3];
    u32 field_CC;
    u8 unknown_D0[0x98];
    s32 field_168;
    u8 unknown_16C[0x4];
    float field_170;
    u8 unknown_174[0x4];
    Ref<Object_24> field_178;
    u8 unknown_17C[0x20];
    Ref<ModelGroups> modelGroups_19C;
    float field_1A0;
    u8 unknown_1A4[0x4];
    s32 field_1A8;
};
static_assert(sizeof(StationaryProp) == 0x1AC);
struct DynShapeDescVector48 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<UnitPartInstance> unitPartInstance_10;
    Ref<Object_16> field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    Ref<StationaryProp> stationaryProp_20;
    float field_24;
    float field_28;
    float field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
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
    float field_80;
    float field_84;
    float field_88;
    u32 field_8C;
    float field_90;
    float field_94;
    float field_98;
    float field_9C;
    s32 field_A0;
    Ref<StationaryProp> stationaryProp_A4;
    Ref<s32> field_A8;
    u32 field_AC;
    u32 field_B0;
    float field_B4;
    float field_B8;
    s32 field_BC;
    s32 field_C0;
    s32 field_C4;
    s32 field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    float field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
};
static_assert(sizeof(DynShapeDescVector48) == 0xFC);
struct UnitPartInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPartInstance) == 0x4);
struct ModelGroups {
    u8 unknown_0[0x160];
    Ref<Object_13> field_160;
};
static_assert(sizeof(ModelGroups) == 0x164);
struct Object_8 {
    u8 unknown_0[0x3D0];
    Ref<Object_25> field_3D0;
};
static_assert(sizeof(Object_8) == 0x3D4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x44];
    Ref<Object_12> field_44;
};
static_assert(sizeof(Object_12) == 0x48);
struct Object_13 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
    u8 unknown_10[0x3C];
    UnitPartInstance field_4C;
    Ref<Object_16> field_50;
};
static_assert(sizeof(Object_13) == 0x54);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
    u8 unknown_40[0x8];
    u32 views;
};
static_assert(sizeof(Node) == 0x4C);
struct Object_15 {
    u8 unknown_0[0x18];
    Ref<Dyn> dyn_18;
    u8 unknown_1C[0x19D0];
    s32 field_19EC;
};
static_assert(sizeof(Object_15) == 0x19F0);
struct Object_16 {
    Ref<Object_18> field_0;
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x54];
    Ref<Object_16> field_54;
};
static_assert(sizeof(Object_17) == 0x58);
struct Object_18 {
    u8 unknown_0[0x14];
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_18) == 0x20);
struct Object_19 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_20) == 0x18);
struct Object_21 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Object_23 {
    u8 unknown_0[0x3C];
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_23) == 0x48);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Dyn {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Dyn) == 0x4);
struct DecalList {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DecalList) == 0x4);
#pragma pack(pop)
}
