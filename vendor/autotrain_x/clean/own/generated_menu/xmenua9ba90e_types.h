// xmenua9ba90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenua9ba90e {
#pragma pack(push, 1)
struct Object_1;
struct Object_3;
struct Object_2;
struct Object_4;
struct Object_7;
struct GuiWidget;
struct GuiListbox;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct GuiManager;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct PointerList;
struct Object_22;

struct Object_1 {
    u8 unknown_0[0x8];
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_2 {
    u8 unknown_0[0x64];
    Object_3 field_64;
};
static_assert(sizeof(Object_2) == 0x6C);
struct Object_4 {
    Ref<Object_4> field_0;
    u8 unknown_4[0x4];
    Ref<Object_2> field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<Object_10> field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
    Ref<Object_11> head;
    s32 size;
    Ref<GuiWidget> position;
    Ref<Object_11> field_10;
    s32 field_14;
    s32 pivot;
    s32 field_1C;
    u8 field_20;
    u8 field_21;
    u8 unknown_22[0x1];
    u8 field_23;
    u8 unknown_24[0x4];
    float scale;
    u8 unknown_2C[0x4];
    float hitOffset;
    float field_34;
    u8 unknown_38[0x8];
    float field_40;
    u8 unknown_44[0x20];
    Object_7 children;
    u8 unknown_6C[0xB];
    u8 field_77;
    u8 unknown_78[0x88];
    s32 secondPair;
    u8 unknown_104[0x10];
    float field_114;
    u8 unknown_118[0xD8];
    u8 field_1F0;
    u8 unknown_1F1[0x3];
};
static_assert(sizeof(GuiWidget) == 0x1F4);
struct GuiListbox {
    u8 unknown_0[0xFC];
    u8 items[497];
    u8 unknown_2ED[0x3];
};
static_assert(sizeof(GuiListbox) == 0x2F0);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<Object_10> field_0;
    u8 unknown_4[0x4];
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    Ref<Object_11> field_0;
    Ref<Object_11> field_4;
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    s32 field_0;
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_16> field_0;
    Ref<Object_17> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 field_0;
    Ref<Object_11> field_4;
    Object_14 field_8;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    Ref<GuiWidget> guiWidget_0;
    Ref<Object_19> field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_19 {
    Ref<Object_19> field_0;
    u8 unknown_4[0x4];
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct PointerList {
    u8 unknown_0[0x4];
    Ref<Object_22> field_4;
    s32 field_8;
};
static_assert(sizeof(PointerList) == 0xC);
struct Object_22 {
    Ref<Object_22> field_0;
    Ref<Object_22> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
#pragma pack(pop)
}
