// xmenu527d40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu527d40e {
#pragma pack(push, 1)
struct Object_2;
struct ControlLayoutScreen;
struct GuiWidget;
struct GuiManager;
struct Object_6;
struct GuiListbox;
struct Object_8;
struct GuiText;
struct Object_10;
struct MainMenuCommandBar;
struct Object_12;
struct HudCounter;
struct HudCounters;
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
struct FrontEndManager;

struct Object_2 {
    Ref<GuiWidget> guiWidget_0;
};
static_assert(sizeof(Object_2) == 0x4);
struct ControlLayoutScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiListbox> guiListbox_18;
    Object_2 groups;
    u8 unknown_20[0x8];
    u8 field_28;
    u8 unknown_29[0x3];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(ControlLayoutScreen) == 0x30);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_6 {
    u8 unknown_0[0x61F];
    u8 field_61F;
};
static_assert(sizeof(Object_6) == 0x620);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_8 {
    Ref<void> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct Object_10 {
    s32 field_0;
};
static_assert(sizeof(Object_10) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_12 {
    u8 unknown_0[0xF0];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_12) == 0xF4);
struct HudCounter {
    Ref<Object_25> root;
    u8 unknown_4[0x24];
    Ref<GuiText> secondText;
    u8 unknown_2C[0x6C];
    float field_98;
    u8 unknown_9C[0x4];
    s32 field_A0;
};
static_assert(sizeof(HudCounter) == 0xA4);
struct HudCounters {
    u8 unknown_0[0x20];
    Ref<Object_15> maxWaitUs;
    s32 field_24;
};
static_assert(sizeof(HudCounters) == 0x28);
struct Object_15 {
    Ref<Object_16> items_0[1];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    Ref<Object_26> field_0;
    u8 unknown_4[0xA1];
    u8 field_A5;
    u8 field_A6;
    u8 field_A7;
    u8 field_A8;
    u8 unknown_A9[0x3];
};
static_assert(sizeof(Object_16) == 0xAC);
struct Object_17 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x54];
    Ref<Object_19> field_54;
};
static_assert(sizeof(Object_18) == 0x58);
struct Object_19 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_27> field_0;
    u8 unknown_4[0x4];
    Ref<GuiWidget> guiWidget_8;
    u8 unknown_C[0x9C];
    u8 field_A8;
    u8 unknown_A9[0x3];
};
static_assert(sizeof(Object_20) == 0xAC);
struct Object_21 {
    Ref<Object_22> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 items_0[1];
    s32 items_4[1];
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Object_24> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FrontEndManager) == 0x4);
#pragma pack(pop)
}
