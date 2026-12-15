// xmenu59d940e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu59d940e {
#pragma pack(push, 1)
struct Object_2;
struct HudMapScreen;
struct UnitPickRows;
struct Unit;
struct Object_5;
struct Object_7;
struct HudMapLayer;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct HudMapIconArray;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct HudMap;
struct Object_23;
struct Node;
struct Material;
struct Object_27;
struct HudMapIcon;
struct GeneratedModel;
struct MeshObject;
struct Geometry;
struct Object_32;
struct Object_33;
struct Object_34;
struct DrawSection;
struct Object_36;
struct Object_37;
struct GuiWidget;
struct Object_39;
struct SzurkeNyil;
struct Object_41;
struct Object_42;
struct Object_43;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct HudMapScreen {
    u8 unknown_0[0x2C];
    s32 field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x68];
    Ref<GuiWidget> guiWidget_A0;
    u8 unknown_A4[0x450];
    Object_2 field_4F4;
    u8 unknown_4FC[0x24];
    Ref<Object_19> field_520;
    u8 unknown_524[0x18];
    u32 selectedUnit;
    float selectedValue;
    Ref<Object_10> iconArray;
    s32 field_548;
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
};
static_assert(sizeof(HudMapScreen) == 0x55C);
struct UnitPickRows {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitPickRows) == 0x4);
struct Unit {
    u8 unknown_0[0x1E4];
    UnitPickRows field_1E4;
};
static_assert(sizeof(Unit) == 0x1E8);
struct Object_5 {
    u8 unknown_0[0x18CC];
    Ref<Object_39> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x7DF];
    Ref<SzurkeNyil> szurkeNyil_21A4[1];
};
static_assert(sizeof(Object_5) == 0x21A8);
struct Object_7 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct HudMapLayer {
    s32 field_0;
    Ref<Object_8> field_4;
    Object_7 field_8;
};
static_assert(sizeof(HudMapLayer) == 0x10);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    Ref<Ref<Object_11>> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_12 {
    Ref<Object_41> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
    Object_12 field_8;
};
static_assert(sizeof(Object_11) == 0x10);
struct HudMapIconArray {
    Ref<Object_14> field_0;
};
static_assert(sizeof(HudMapIconArray) == 0x4);
struct Object_14 {
    Ref<s32> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    Ref<Object_2> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    Ref<Object_16> field_0;
    Ref<Object_16> field_4;
    Ref<Object_16> field_8;
    u32 field_C;
    Ref<Object_17> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_16) == 0x18);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    u8 field_8;
    u8 unknown_9[0x6B];
    float field_74;
};
static_assert(sizeof(Object_17) == 0x78);
struct Object_18 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Object_19 {
    u8 unknown_0[0x3D0];
    Ref<Object_19> field_3D0;
};
static_assert(sizeof(Object_19) == 0x3D4);
struct Object_20 {
    Ref<Object_2> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    Ref<Object_2> field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct HudMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMap) == 0x4);
struct Object_23 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct Node {
    Ref<Object_27> vtable;
    u8 unknown_4[0x30];
    Ref<Node> firstChild;
};
static_assert(sizeof(Node) == 0x38);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_27 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_27) == 0x10);
struct HudMapIcon {
    u8 unknown_0[0xF8];
    float width;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    float field_10C;
    float field_110;
    float field_114;
    s32 field_118;
};
static_assert(sizeof(HudMapIcon) == 0x11C);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Object_34 {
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
};
static_assert(sizeof(Object_34) == 0x30);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    u8 unknown_C[0x4];
    s32 adoptedSubstreams;
    u8 unknown_14[0x4];
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_39 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_39) == 0x2C);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
struct Object_41 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_41) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
#pragma pack(pop)
}
