// xmenuacb380e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuacb380e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct GuiGrid;
struct Object_5;
struct Object_6;
struct GuiModel;
struct Object_9;
struct Object_10;
struct GeneratedModel;
struct Object_12;
struct MeshObject;
struct Material;
struct Object_15;
struct Object_16;
struct Object_17;
struct GuiClipBox;
struct Object_19;
struct Object_20;
struct GuiFrameBox;
struct Object_22;
struct Object_23;
struct Object_24;
struct GuiRecord2C;
struct Object_27;
struct Object_26;
struct Object_28;
struct Effect;
struct Object_30;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct GuiGrid {
    u8 unknown_0[0xEC];
    Object_1 columns;
    u8 unknown_F8[0x4];
    s32 field_FC;
    s32 secondPair;
    float cellSize;
};
static_assert(sizeof(GuiGrid) == 0x108);
struct Object_5 {
    u8 unknown_0[0x14];
    u32 field_14;
};
static_assert(sizeof(Object_5) == 0x18);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct GuiModel {
    s32 field_0;
    u8 unknown_4[0x90];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0x24];
    Ref<GeneratedModel> model;
    s32 scene;
    char field_F4;
    u8 unknown_F5[0xB];
    char field_100;
    u8 unknown_101[0xB];
    String field_10C;
    String field_114;
};
static_assert(sizeof(GuiModel) == 0x11C);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct GeneratedModel {
    s32 vtable;
    u8 unknown_4[0x30];
    Ref<GeneratedModel> firstChild;
    u8 unknown_38[0x4];
    Ref<GeneratedModel> nextSibling;
};
static_assert(sizeof(GeneratedModel) == 0x40);
struct Object_12 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Material {
    u8 unknown_0[0x7C];
    Ref<Effect> shader;
};
static_assert(sizeof(Material) == 0x80);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0xF4];
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    String field_10C;
    String field_114;
};
static_assert(sizeof(Object_17) == 0x11C);
struct GuiClipBox {
    u8 unknown_0[0x18];
    float borderWidth104;
    float field_1C;
    float field_20;
    float field_24;
    u8 unknown_28[0xC4];
    float field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
};
static_assert(sizeof(GuiClipBox) == 0x10C);
struct Object_19 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct GuiFrameBox {
    u8 unknown_0[0x18];
    char pivot;
    u8 unknown_19[0x33];
    Ref<GeneratedModel> sceneNode;
    u8 unknown_50[0x24];
    u8 field_74;
    u8 unknown_75[0x77];
    u16 stateIndex;
    u8 unknown_EE[0x6];
    s32 firstPair;
    s32 field_F8;
    u8 unknown_FC[0x4];
    u8 secondPair;
    u8 unknown_101[0x3];
    s32 field_104;
    s32 field_108;
    char field_10C;
    u8 unknown_10D[0xB];
};
static_assert(sizeof(GuiFrameBox) == 0x118);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x8];
    s32 field_8;
    char field_C;
    u8 unknown_D[0xB];
};
static_assert(sizeof(Object_24) == 0x18);
struct GuiRecord2C {
    Ref<Object_28> field_0;
    String field_4;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(GuiRecord2C) == 0x2C);
struct Object_27 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct Object_26 {
    Ref<Object_28> field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    Object_27 field_1C;
};
static_assert(sizeof(Object_26) == 0x2C);
struct Object_28 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
#pragma pack(pop)
}
