// xmenuabf770y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuabf770y {
#pragma pack(push, 1)
struct GuiSection;
struct Geometry;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_10;
struct Object_9;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_20;
struct Material;
struct DrawSection;
struct SizedStoragePool;
struct GuiFrameBox;
struct Object_25;
struct Object_26;
struct Object_27;
struct GeneratedModel;
struct Object_29;

struct GuiSection {
    u8 unknown_0[0x20];
    float clockwise10c;
    float textureMode110;
    u8 unknown_28[0x24];
    Ref<GeneratedModel> generatedModel_4C;
    u32 field_50;
    u8 unknown_54[0x20];
    u8 field_74;
    u8 unknown_75[0x1F];
    u32 field_94;
    u8 unknown_98[0x5C];
    float field_F4;
    float field_F8;
    float field_FC;
    float field_100;
    float field_104;
    float field_108;
    u8 field_10C;
    u8 unknown_10D[0x3];
    s32 field_110;
    s32 field_114;
    float field_118;
    float field_11C;
    float field_120;
    float field_124;
    s32 field_128;
};
static_assert(sizeof(GuiSection) == 0x12C);
struct Geometry {
    u8 unknown_0[0x60];
    Ref<Object_8> field_60;
};
static_assert(sizeof(Geometry) == 0x64);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Object_9> field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x14];
    s32 field_28;
    u8 unknown_2C[0x8];
    s32 field_34;
    Ref<Object_11> field_38;
    Ref<Object_12> field_3C;
    Ref<Object_13> field_40;
    Ref<Object_14> field_44;
};
static_assert(sizeof(Object_7) == 0x48);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_9 {
    u8 items_0[1];
};
static_assert(sizeof(Object_9) == 0x1);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_18 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_17 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u8 items_6[6];
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_19 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u32 field_6;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_20) == 0xC);
struct Material {
    u8 unknown_0[0x4];
    s32 references;
};
static_assert(sizeof(Material) == 0x8);
struct DrawSection {
    u8 unknown_0[0x4];
    s32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
    u8 unknown_1C[0x4];
    Ref<Material> material;
};
static_assert(sizeof(DrawSection) == 0x24);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GuiFrameBox {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    float size;
    float field_24;
    u8 unknown_28[0x24];
    Ref<GeneratedModel> sceneNode;
    u32 colour;
    u8 unknown_54[0x20];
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
    u16 stateIndex;
    u8 unknown_EE[0x2];
    u32 states;
    s32 firstPair;
    u8 unknown_F8[0x8];
    u8 secondPair;
    u8 unknown_101[0x3];
    String field_104;
};
static_assert(sizeof(GuiFrameBox) == 0x10C);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    s32 field_0;
    u8 unknown_4[0x8];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
#pragma pack(pop)
}
