// xmenu5eca90e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5eca90e {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct MultiModeSelectorScreen;
struct SessionFilter;
struct Session;
struct FrontEnd;
struct MultiMenu;
struct GuiWidget;
struct InputManager;
struct Object_11;
struct Object_12;
struct MainMenuCommandBar;
struct AutoTest;
struct HudObjectivesScreen;
struct InGameInterface;
struct GuiManager;
struct CharacterString;
struct Logic_error_std;
struct Object_20;
struct Object_21;
struct Object_22;
struct GuiListbox;
struct MultiMainMenu;
struct HudCounters;
struct Object_26;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MultiModeSelectorScreen {
    u8 unknown_0[0x8];
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    u32 field_18;
    Ref<Object_22> field_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    u8 unknown_2C[0x4];
    GuiScroller field_30;
    u8 unknown_34[0x8];
    GuiScroller field_3C;
    u8 unknown_40[0x50];
    Ref<GuiWidget> guiWidget_90;
    u8 unknown_94[0x2];
    u8 field_96;
    u8 unknown_97[0x5];
    Ref<GuiListbox> guiListbox_9C;
    u8 unknown_A0[0x4];
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    u8 unknown_AC[0x4];
    Ref<GuiWidget> guiWidget_B0;
    Object_3 field_B4;
    u8 unknown_BC[0x18];
    u8 field_D4;
    u8 unknown_D5[0xB];
    u8 field_E0;
    u8 unknown_E1[0x3];
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    u8 unknown_F4[0x4];
    s32 field_F8;
    float field_FC;
};
static_assert(sizeof(MultiModeSelectorScreen) == 0x100);
struct SessionFilter {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionFilter) == 0x4);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x650];
    SessionFilter field_650;
    u8 unknown_654[0x189C];
    Session field_1EF0;
    u8 unknown_1EF4[0x298];
    u8 field_218C;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(FrontEnd) == 0x2190);
struct MultiMenu {
    u8 unknown_0[0x40];
    Ref<MultiMainMenu> multiMainMenu_40;
};
static_assert(sizeof(MultiMenu) == 0x44);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0x78];
    Ref<u8> field_F0;
    float firstPair;
    u8 unknown_F8[0x34];
    float field_12C;
    float field_130;
    float field_134;
};
static_assert(sizeof(GuiWidget) == 0x138);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_11 {
    u8 unknown_0[0x60];
    Ref<Object_12> field_60;
};
static_assert(sizeof(Object_11) == 0x64);
struct Object_12 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_12) == 0x8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct HudObjectivesScreen {
    s32 vtable;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    Ref<GuiWidget> guiWidget_10;
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
    Ref<GuiWidget> guiWidget_24;
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> guiWidget_34;
    Ref<GuiWidget> guiWidget_38;
    Ref<GuiWidget> guiWidget_3C;
    u8 unknown_40[0x4];
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x4];
    s32 field_54;
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    u8 field_64;
    u8 unknown_65[0x3];
    s32 field_68;
    s32 field_6C;
    u8 field_70;
    u8 unknown_71[0x3];
};
static_assert(sizeof(HudObjectivesScreen) == 0x74);
struct InGameInterface {
    u8 unknown_0[0xBC];
    s32 field_BC;
    u8 unknown_C0[0x8];
    Ref<HudCounters> hudCounters_C8;
};
static_assert(sizeof(InGameInterface) == 0xCC);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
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
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x3];
};
static_assert(sizeof(Object_21) == 0xD8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct MultiMainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMainMenu) == 0x4);
struct HudCounters {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudCounters) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
