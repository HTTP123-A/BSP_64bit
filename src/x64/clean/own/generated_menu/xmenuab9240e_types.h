// xmenuab9240e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuab9240e {
#pragma pack(push, 1)
struct GuiText;
struct Font;
struct Object_3;
struct Object_4;
struct Object_5;
struct Geometry;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_15;
struct FloatArray;
struct Object_17;
struct GuiCurve;
struct Object_18;
struct Object_19;
struct Object_21;
struct Object_20;
struct Object_22;
struct Object_24;
struct Object_23;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct GeneratedModel;
struct Object_31;
struct Material;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct GuiTimedEntry;
struct GuiWidget;
struct GuiSection;
struct TaggedValue;
struct Object_41;
struct Object_43;
struct Object_42;
struct Object_44;

struct GuiText {
    s32 vtable;
    u8 unknown_4[0xE8];
    u32 text;
    Ref<Object_3> field_F0;
    s32 source;
    s32 field_F8;
    u8 field_FC;
    u8 unknown_FD[0x3];
    s32 alignment;
    s32 field_104;
    Ref<Font> font;
    float field_10C;
    s32 field_110;
    float width;
    u8 field_118;
    u8 unknown_119[0x3];
    s32 field_11C;
    s32 field_120;
    s32 field_124;
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    s32 field_134;
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    s32 field_144;
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    s32 field_158;
    u8 field_15C;
    u8 unknown_15D[0x3];
    s32 field_160;
    float field_164;
    s32 field_168;
    s32 field_16C;
    s32 field_170;
    s32 alphaFactor;
    float field_178;
    s32 field_17C;
    u32 field_180;
    Ref<GeneratedModel> generatedModel_184;
    s32 secondNode;
    float firstGlyphX;
    float field_190;
    u8 unknown_194[0x4];
    s32 field_198;
    s32 field_19C;
    s32 field_1A0;
    s32 field_1A4;
    s32 field_1A8;
    s32 field_1AC;
    s32 field_1B0;
    u8 field_1B4;
    u8 unknown_1B5[0xB];
    s32 field_1C0;
    s32 field_1C4;
    s32 field_1C8;
    s32 field_1CC;
    s32 field_1D0;
    u8 unknown_1D4[0x4];
    float glyphScale;
    u8 unknown_1DC[0x10];
    s32 field_1EC;
    u8 field_1F0;
    u8 unknown_1F1[0x3];
};
static_assert(sizeof(GuiText) == 0x1F4);
struct Font {
    u8 unknown_0[0x14];
    u16 lineHeight;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Font) == 0x18);
struct Object_3 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x10];
    u16 field_10;
    u16 field_12;
    u16 field_14;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_4) == 0x18);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x14];
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_5) == 0x48);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_7 {
    u8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x1);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct FloatArray {
    s32 field_0;
    s32 field_4;
    s32 sceneReferenceKind;
};
static_assert(sizeof(FloatArray) == 0xC);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct GuiCurve {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> sceneNode;
    u8 unknown_50[0x24];
    u8 field_74;
    u8 unknown_75[0x1F];
    u32 field_94;
    u8 unknown_98[0xC];
    u32 field_A4;
    u8 unknown_A8[0xC];
    u32 field_B4;
    u8 unknown_B8[0xC];
    u32 field_C4;
    u8 unknown_C8[0x24];
    Object_15 field_EC;
    FloatArray field_F8;
    u32 field_104;
    s32 field_108;
    Ref<Object_23> field_10C;
    s32 field_110;
    u8 unknown_114[0x18];
    Ref<Material> material_12C;
    Object_17 field_130;
};
static_assert(sizeof(GuiCurve) == 0x13C);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_21 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_20 {
    Object_21 items_0[2];
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_22 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_24 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_23 {
    Object_24 items_0[2];
};
static_assert(sizeof(Object_23) == 0x10);
struct Object_25 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_33 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_33) == 0x8);
struct Object_34 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct GuiTimedEntry {
    u8 unknown_0[0x8];
    Ref<GuiWidget> parameter;
    float field_C;
    float field_10;
};
static_assert(sizeof(GuiTimedEntry) == 0x14);
struct GuiWidget {
    u8 unknown_0[0xF4];
    float firstPair;
    s32 field_F8;
    u8 unknown_FC[0x4];
    s32 secondPair;
};
static_assert(sizeof(GuiWidget) == 0x104);
struct GuiSection {
    s32 textureNameEc;
    u8 unknown_4[0x48];
    Ref<GeneratedModel> generatedModel_4C;
    u8 unknown_50[0x24];
    u8 field_74;
    u8 unknown_75[0x77];
    String field_EC;
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
    s32 field_110;
    Ref<Object_44> field_114;
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    s32 field_124;
};
static_assert(sizeof(GuiSection) == 0x128);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_41 {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Object_41) == 0x8);
struct Object_43 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_43) == 0x10);
struct Object_42 {
    u8 unknown_0[0xF4];
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
    s32 field_110;
    Ref<Object_44> field_114;
    Object_43 field_118;
};
static_assert(sizeof(Object_42) == 0x128);
struct Object_44 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_44) == 0x8);
#pragma pack(pop)
}
