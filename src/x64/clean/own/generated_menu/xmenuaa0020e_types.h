// xmenuaa0020e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaa0020e {
#pragma pack(push, 1)
struct StringMap;
struct Object_4;
struct Localization;
struct Stream;
struct Object_6;
struct Object_7;
struct Object_9;
struct Object_8;
struct Object_10;
struct WideString;
struct Object_12;
struct Object_13;
struct Object_14;
struct VfsManager;
struct Object_16;
struct GuiCameraStoreTree;
struct Object_19;
struct GuiManager;
struct GuiLayout;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct GuiButton;
struct Object_28;
struct Object_30;
struct GuiText;
struct Object_31;
struct Object_32;
struct Node;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct GuiWidget;
struct Object_40;
struct Object_41;
struct Object_42;

struct StringMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StringMap) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<Object_14> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Localization {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
    u32 tableNamesLimit;
    StringMap field_14;
    u8 unknown_18[0x3FFC];
    s32 field_4014;
    String field_4018;
    Object_4 field_4020;
    Object_4 field_4030;
};
static_assert(sizeof(Localization) == 0x4040);
struct Stream {
    u8 unknown_0[0x4];
    u32 actual;
};
static_assert(sizeof(Stream) == 0x8);
struct Object_6 {
    s32 field_0;
    String field_4;
    Ref<Object_4> field_C;
    s32 field_10;
    Ref<Object_4> field_14;
    Ref<Object_4> field_18;
    s32 field_1C;
    s32 field_20;
    String field_24;
    String field_2C;
    u32 field_34;
};
static_assert(sizeof(Object_6) == 0x38);
struct Object_7 {
    u8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x1);
struct Object_9 {
    u16 field_0;
};
static_assert(sizeof(Object_9) == 0x2);
struct Object_8 {
    Object_9 items_0[1];
};
static_assert(sizeof(Object_8) == 0x2);
struct Object_10 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_10) == 0x8);
struct WideString {
    u8 unknown_0[0x4];
    Ref<Object_10> text;
};
static_assert(sizeof(WideString) == 0x8);
struct Object_12 {
    u32 items_0[1];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_14) == 0x8);
struct VfsManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VfsManager) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct GuiCameraStoreTree {
    Ref<GuiCameraStoreTree> guiCameraStoreTree_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(GuiCameraStoreTree) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_38> field_4;
    Ref<Object_38> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct GuiManager {
    u8 unknown_0[0x8];
    GuiCameraStoreTree field_8;
    u8 unknown_10[0x4];
    Object_19 pages;
};
static_assert(sizeof(GuiManager) == 0x24);
struct GuiLayout {
    u8 unknown_0[0x4];
    s32 vtDefaultRes;
};
static_assert(sizeof(GuiLayout) == 0x8);
struct Object_21 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
};
static_assert(sizeof(Object_21) == 0x18);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0xC];
    Ref<Object_23> field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    u8 unknown_10[0x4];
    float field_14;
    Ref<Node> node_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct Object_24 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
    Ref<Object_26> field_8;
};
static_assert(sizeof(Object_25) == 0xC);
struct Object_26 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct GuiButton {
    s32 down;
    u8 unknown_4[0xE8];
    s32 field_EC;
    s32 field_F0;
    String labelName;
};
static_assert(sizeof(GuiButton) == 0xFC);
struct Object_28 {
    u8 unknown_0[0xEC];
    s32 field_EC;
    s32 field_F0;
    String field_F4;
};
static_assert(sizeof(Object_28) == 0xFC);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct GuiText {
    u8 unknown_0[0x64];
    Object_30 children;
    u8 unknown_6C[0x88];
    String source;
};
static_assert(sizeof(GuiText) == 0xFC);
struct Object_31 {
    Ref<Object_31> field_0;
    u8 unknown_4[0x4];
    Ref<GuiText> guiText_8;
};
static_assert(sizeof(Object_31) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct Object_34 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    float field_14;
};
static_assert(sizeof(Object_34) == 0x18);
struct Object_35 {
    float field_0;
    Ref<Object_36> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    s32 field_10;
    float field_14;
    Ref<Node> node_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_36) == 0x24);
struct Object_37 {
    u8 unknown_0[0xFC];
    s32 field_FC;
};
static_assert(sizeof(Object_37) == 0x100);
struct Object_38 {
    Ref<Object_37> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
    s32 head;
    Ref<Object_42> size;
    s32 position;
};
static_assert(sizeof(GuiWidget) == 0x10);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_41> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    Ref<Object_41> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_42) == 0x8);
#pragma pack(pop)
}
