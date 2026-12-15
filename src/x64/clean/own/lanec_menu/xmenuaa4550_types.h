// xmenuaa4550_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaa4550 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Bad_alloc_std;
struct Object_5;
struct Object_7;
struct GuiManager;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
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
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct Object_53;
struct Object_54;
struct Object_55;
struct GuiFrameBox;
struct Object_57;
struct Object_58;
struct GuiSection;
struct GeneratedModel;
struct Geometry;
struct Object_63;
struct Object_64;
struct Object_65;
struct LogicalVertexStream;
struct Object_67;
struct GuiWidget;
struct DrawSection;
struct GuiNineSliceTemplate;
struct Object_71;
struct Object_72;
struct Object_73;
struct Object_74;
struct Object_75;
struct Object_76;
struct SceneNode;
struct Object_78;
struct Object_79;

struct Object_1 {
    s32 field_0;
};
static_assert(sizeof(Object_1) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct GuiManager {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    u8 unknown_8[0xC];
    Object_7 pages;
};
static_assert(sizeof(GuiManager) == 0x20);
struct Object_8 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    Ref<GuiManager> guiManager_0;
    u32 field_4;
    u8 unknown_8[0x4];
    u32 field_C;
    Ref<Ref<Object_13>> field_10;
    Ref<Object_14> field_14;
    s32 field_18;
    u32 field_1C;
    Ref<s32> field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_9) == 0x2C);
struct Object_10 {
    Ref<Object_16> items_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    Ref<GuiManager> guiManager_0;
    u32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4C];
    Ref<SceneNode> sceneNode_4C;
    u8 unknown_50[0x14];
    GuiManager field_64;
};
static_assert(sizeof(Object_13) == 0x84);
struct Object_14 {
    Ref<GuiManager> guiManager_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4C];
    Ref<SceneNode> sceneNode_4C;
    u8 unknown_50[0x20];
    Ref<Object_16> field_70;
};
static_assert(sizeof(Object_16) == 0x74);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_78> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<Object_79> items_0[1];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    Ref<Object_31> field_0;
    Ref<Object_32> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    Ref<Object_42> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_42> field_0;
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct Object_40 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct Object_44 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
struct Object_45 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
struct Object_46 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_46) == 0x8);
struct Object_47 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_47) == 0x8);
struct Object_48 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_48) == 0x8);
struct Object_49 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_49) == 0x8);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    s32 field_0;
};
static_assert(sizeof(Object_51) == 0x4);
struct Object_52 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_52) == 0x8);
struct Object_53 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_53) == 0xC);
struct Object_54 {
    u8 unknown_0[0x4];
    Ref<Object_55> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_54) == 0xC);
struct Object_55 {
    Ref<Object_55> field_0;
    Ref<Ref<Object_55>> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_55) == 0xC);
struct GuiFrameBox {
    u8 unknown_0[0x4];
    s32 container08;
    u8 unknown_8[0x4];
    float position;
    float pieces14;
    u8 unknown_14[0x148];
    u8 field_15C;
    u8 unknown_15D[0x3];
    s32 field_160;
    float field_164;
    s32 field_168;
    s32 field_16C;
    s32 field_170;
    s32 field_174;
};
static_assert(sizeof(GuiFrameBox) == 0x178);
struct Object_57 {
    u8 field_0;
};
static_assert(sizeof(Object_57) == 0x1);
struct Object_58 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    String field_10;
    float field_18;
    String field_1C;
    String field_24;
    String field_2C;
    String field_34;
    String field_3C;
    s32 field_44;
};
static_assert(sizeof(Object_58) == 0x48);
struct GuiSection {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> generatedModel_4C;
};
static_assert(sizeof(GuiSection) == 0x50);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_63 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_63) == 0x8);
struct Object_64 {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x18];
    s32 field_50;
    u8 unknown_54[0x4];
    s32 field_58;
};
static_assert(sizeof(Object_64) == 0x5C);
struct Object_65 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_65) == 0xC);
struct LogicalVertexStream {
    u8 unknown_0[0x8];
    s32 mapped;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(LogicalVertexStream) == 0x14);
struct Object_67 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_67) == 0x8);
struct GuiWidget {
    u32 table;
    u8 unknown_4[0x14];
    u32 pivot;
    u8 unknown_1C[0x30];
    Ref<GeneratedModel> sceneNode;
    u8 unknown_50[0x20];
    s32 parent;
    u8 unknown_74[0x94];
    Ref<Object_76> field_108;
};
static_assert(sizeof(GuiWidget) == 0x10C);
struct DrawSection {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DrawSection) == 0x4);
struct GuiNineSliceTemplate {
    s32 vtable;
    s32 icon;
    s32 field_8;
    float field_C;
    float extraHeight;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(GuiNineSliceTemplate) == 0x34);
struct Object_71 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_71) == 0x8);
struct Object_72 {
    float field_0;
    float field_4;
    s32 field_8;
};
static_assert(sizeof(Object_72) == 0xC);
struct Object_73 {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_73) == 0x10);
struct Object_74 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_74) == 0x8);
struct Object_75 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_75) == 0x8);
struct Object_76 {
    u8 unknown_0[0x14];
    u16 field_14;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_76) == 0x18);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
struct Object_78 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_78) == 0x4);
struct Object_79 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_79) == 0x4);
#pragma pack(pop)
}
