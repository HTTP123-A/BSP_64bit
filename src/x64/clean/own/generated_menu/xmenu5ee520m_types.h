// xmenu5ee520m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5ee520m {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct HudObjectivesScreen;
struct Object_4;
struct Object_6;
struct Object_7;
struct GuiWidget;
struct Object_9;
struct Objective;
struct Object_11;
struct Object_12;
struct GuiListbox;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct HudObjectivesScreen {
    u8 unknown_0[0x2C];
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiListbox> guiListbox_34;
    Ref<GuiWidget> guiWidget_38;
    u8 unknown_3C[0x4];
    Object_2 lists;
    Object_3 field_50;
    s32 field_60;
    u8 field_64;
    u8 field_65;
    u8 unknown_66[0x2];
};
static_assert(sizeof(HudObjectivesScreen) == 0x68);
struct Object_4 {
    float field_0;
    float field_4;
    String field_8;
    u32 field_10;
    u8 unknown_14[0x4];
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
};
static_assert(sizeof(Object_4) == 0x34);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
    u8 unknown_18F0[0x8B4];
    s32 items_21A4[1];
};
static_assert(sizeof(Object_7) == 0x21A8);
struct GuiWidget {
    s32 vtable[1];
    Ref<Object_9> head;
    u8 unknown_8[0x10C];
    float field_114;
};
static_assert(sizeof(GuiWidget) == 0x118);
struct Object_9 {
    Ref<Object_9> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Objective {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Objective) == 0x1C);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
#pragma pack(pop)
}
