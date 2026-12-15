// xmenuab5850e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuab5850e {
#pragma pack(push, 1)
struct Object_1;
struct GuiTextureRef;
struct Object_4;
struct Object_5;
struct Bad_alloc_std;
struct Object_7;
struct GuiRecord;
struct Object_10;
struct GuiIcon;
struct LogicalTextureBase;
struct Object_12;
struct Object_14;
struct GuiText;
struct GeneratedModel;
struct MeshObject;
struct Object_17;
struct Object_18;
struct Object_19;
struct TextContext;
struct Object_21;
struct Object_22;
struct WideString;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<GuiTextureRef> guiTextureRef_4;
    Ref<GuiTextureRef> guiTextureRef_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct GuiTextureRef {
    Ref<LogicalTextureBase> logicalTextureBase_0;
    String field_4;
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
    u8 field_3C;
    u8 field_3D;
    u8 unknown_3E[0x2];
};
static_assert(sizeof(GuiTextureRef) == 0x40);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct GuiRecord {
    u8 unknown_0[0x40];
    s32 field_40;
    Ref<Object_7> field_44;
};
static_assert(sizeof(GuiRecord) == 0x48);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct GuiIcon {
    u8 unknown_0[0x18];
    float pivot;
    float field_1C;
    float size;
    float field_24;
    u8 unknown_28[0xC4];
    u16 currentState;
    u8 unknown_EE[0x2];
    Object_10 states;
};
static_assert(sizeof(GuiIcon) == 0xFC);
struct LogicalTextureBase {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(LogicalTextureBase) == 0x8);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct GuiText {
    u8 unknown_0[0x4C];
    Ref<GeneratedModel> sceneNode;
    u8 unknown_50[0x14];
    Object_14 children;
    u8 unknown_6C[0x94];
    s32 alignment;
    s32 field_104;
    u8 unknown_108[0xC];
    float width;
    u8 unknown_118[0x70];
    Ref<GeneratedModel> secondNode;
    u8 unknown_18C[0x64];
    u8 field_1F0;
    u8 unknown_1F1[0x3];
};
static_assert(sizeof(GuiText) == 0x1F4);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x20];
    s32 field_20;
};
static_assert(sizeof(Object_18) == 0x24);
struct Object_19 {
    Ref<Object_19> field_0;
    u8 unknown_4[0x4];
    Ref<Object_27> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct TextContext {
    u8 unknown_0[0x108];
    Ref<Object_26> field_108;
    u8 unknown_10C[0x8C];
    Ref<Object_21> field_198;
    Ref<Object_21> field_19C;
    u8 unknown_1A0[0x20];
    String field_1C0;
    u8 unknown_1C8[0x24];
    s32 field_1EC;
};
static_assert(sizeof(TextContext) == 0x1F0);
struct Object_21 {
    s32 items_0[1];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct WideString {
    s32 length;
    Ref<char> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_25) == 0x2C);
struct Object_26 {
    u8 unknown_0[0x18];
    float field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
