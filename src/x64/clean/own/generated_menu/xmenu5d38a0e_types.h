// xmenu5d38a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5d38a0e {
#pragma pack(push, 1)
struct HudPauseMultiScreen;
struct GuiManager;
struct MenuRecords;
struct LinkedList;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct CharacterString;
struct Logic_error_std;
struct GuiScroller;
struct MultiMainMenuScreen;
struct Object_15;
struct Object_16;
struct Object_17;
struct GuiListbox;
struct InputManager;
struct Object_20;
struct Object_21;
struct Object_22;
struct MainMenuCommandBar;
struct MultiMenu;

struct HudPauseMultiScreen {
    u8 unknown_0[0x10];
    s32 page;
};
static_assert(sizeof(HudPauseMultiScreen) == 0x14);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct MenuRecords {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuRecords) == 0x4);
struct LinkedList {
    s32 field_0;
};
static_assert(sizeof(LinkedList) == 0x4);
struct Object_6 {
    u8 unknown_0[0x1098];
    s32 field_1098;
};
static_assert(sizeof(Object_6) == 0x109C);
struct Object_7 {
    u8 unknown_0[0x5C];
    Ref<Object_8> field_5C;
};
static_assert(sizeof(Object_7) == 0x60);
struct Object_8 {
    u8 unknown_0[0x28];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiMainMenuScreen {
    s32 base;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x8];
    Ref<GuiListbox> guiListbox_18;
    Ref<GuiListbox> guiListbox_1C;
    u8 unknown_20[0x18];
    Ref<Object_20> field_38;
    Ref<Object_21> field_3C;
    u8 unknown_40[0x14];
    Ref<Object_15> selectionF4;
    Ref<Object_15> field_58;
    Ref<Object_22> field_5C;
    GuiScroller field_60;
    u8 unknown_64[0x44];
    u8 field_A8;
    u8 unknown_A9[0x17];
    Ref<Object_15> field_C0;
    u8 unknown_C4[0x28];
    s32 field_EC;
};
static_assert(sizeof(MultiMainMenuScreen) == 0xF0);
struct Object_15 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(Object_15) == 0xD8);
struct Object_16 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_16) == 0x50);
struct Object_17 {
    u8 unknown_0[0x27];
    u8 field_27;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x2];
    u8 field_2C;
    u8 field_2D;
    u8 unknown_2E[0x3B];
    u8 field_69;
    u8 unknown_6A[0x2];
};
static_assert(sizeof(Object_17) == 0x6C);
struct GuiListbox {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0xD];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(GuiListbox) == 0x88);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
#pragma pack(pop)
}
