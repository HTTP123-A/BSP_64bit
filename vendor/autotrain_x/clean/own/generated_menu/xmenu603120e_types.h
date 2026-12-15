// xmenu603120e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu603120e {
#pragma pack(push, 1)
struct GuiScroller;
struct Length_error_std;
struct HudPauseScreen;
struct Object_5;
struct Object_6;
struct HudOrderScreen;
struct HudShipScreen;
struct Object_9;
struct GuiWidget;
struct GuiText;
struct Object_14;
struct Object_13;
struct Object_12;
struct Game;
struct MainMenuCommandBar;
struct Object_17;
struct Object_18;
struct Objective;
struct GuiListbox;
struct Object_21;
struct Object_22;
struct AutoTest;
struct OptionsMenu;
struct FrontEndScreen;
struct InputManager;
struct Object_27;
struct MenuPromptScreen;
struct Object_29;
struct HudPauseCheatScreen;
struct GuiManager;
struct HudGaugeNeedle;
struct BSP;
struct Math;
struct Object_35;
struct Object_36;
struct PleaseWaitScreen;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct HudScoringScreen;
struct Object_44;
struct Object_45;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct MultiMenu;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct HudPauseScreen {
    u8 unknown_0[0x8];
    u8 widgetListenerVtable;
    u8 unknown_9[0x7];
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<GuiWidget> widgets;
    Ref<Object_46> field_18;
    Ref<Object_47> field_1C;
    u8 unknown_20[0x4];
    Ref<GuiListbox> guiListbox_24;
    u8 unknown_28[0x4];
    Ref<GuiListbox> cheatList;
    Ref<GuiListbox> guiListbox_30;
    Ref<GuiListbox> guiListbox_34;
    u8 unknown_38[0x18];
    Ref<GuiWidget> guiWidget_50;
    Ref<Object_48> field_54;
    Ref<Object_49> field_58;
    Ref<GuiWidget> guiWidget_5C;
    Ref<GuiWidget> guiWidget_60;
    u8 unknown_64[0x38];
    GuiScroller scroller;
    u8 unknown_A0[0x58];
    float field_F8;
    u8 unknown_FC[0x18];
    u32 field_114;
    Ref<char> sizedStoragePool_118;
    u8 unknown_11C[0x4];
    Length_error_std field_120;
    u8 unknown_128[0x4];
    s32 stringListHead;
    s32 stringListSize;
    u8 unknown_134[0x4];
    Ref<GuiText> guiText_138;
    Ref<GuiWidget> guiWidget_13C;
    Ref<GuiText> guiText_140;
    Ref<GuiText> guiText_144;
    Ref<GuiText> guiText_148;
    Ref<GuiText> guiText_14C;
    Ref<GuiText> guiText_150;
    Ref<GuiText> guiText_154;
    Ref<GuiText> guiText_158;
    Ref<GuiText> guiText_15C;
    Ref<GuiText> guiText_160;
};
static_assert(sizeof(HudPauseScreen) == 0x164);
struct Object_5 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x60];
    Ref<Object_9> field_60;
    Ref<HudOrderScreen> hudOrderScreen_64;
    u8 unknown_68[0x10];
    Ref<HudShipScreen> hudShipScreen_78;
    u8 unknown_7C[0x5C];
    Ref<FrontEndScreen> frontEndScreen_D8;
    u8 unknown_DC[0x4];
    Ref<FrontEndScreen> frontEndScreen_E0;
};
static_assert(sizeof(Object_6) == 0xE4);
struct HudOrderScreen {
    u8 unknown_0[0x81];
    u8 field_81;
    u8 field_82;
    u8 unknown_83[0x1];
};
static_assert(sizeof(HudOrderScreen) == 0x84);
struct HudShipScreen {
    u8 unknown_0[0x156];
    u8 field_156;
    u8 field_157;
};
static_assert(sizeof(HudShipScreen) == 0x158);
struct Object_9 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_14 {
    u8 unknown_0[0x3];
    Ref<char> sizedStoragePool_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_13 {
    u8 unknown_0[0x1];
    u8 items_1[7];
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_12 {
    u8 unknown_0[0x7C];
    Object_13 field_7C;
    s32 field_84;
    u8 unknown_88[0x14];
    s32 field_9C;
};
static_assert(sizeof(Object_12) == 0xA0);
struct Game {
    u8 unknown_0[0x38];
    Ref<Object_22> field_38;
    u8 unknown_3C[0x18B0];
    s32 localPlayer;
    u8 unknown_18F0[0x6F4];
    s32 sessionMode;
    u8 unknown_1FE8[0x1A4];
    u8 paused;
    u8 unknown_218D[0x17];
    s32 sightings[1];
};
static_assert(sizeof(Game) == 0x21A8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
    u8 active;
    u8 shown;
    u8 unknown_6[0x2];
};
static_assert(sizeof(MainMenuCommandBar) == 0x8);
struct Object_17 {
    u8 unknown_0[0x4];
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_18> field_0;
    u8 unknown_4[0x4];
    Ref<Objective> objective_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct Objective {
    u8 unknown_0[0xC];
    u32 text;
    u8 unknown_10[0x8];
    s32 field_18;
};
static_assert(sizeof(Objective) == 0x1C);
struct GuiListbox {
    u8 unknown_0[0x104];
    s32 rowCount;
    u8 unknown_108[0x5C];
    s32 firstOfPage;
};
static_assert(sizeof(GuiListbox) == 0x168);
struct Object_21 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_21) == 0xC);
struct Object_22 {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(Object_22) == 0x64);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct OptionsMenu {
    u8 unknown_0[0x4];
    Ref<Ref<OptionsMenu>> field_4;
};
static_assert(sizeof(OptionsMenu) == 0x8);
struct FrontEndScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(FrontEndScreen) == 0x8);
struct InputManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InputManager) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct HudPauseCheatScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> guiWidget_8;
};
static_assert(sizeof(HudPauseCheatScreen) == 0xC);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct HudGaugeNeedle {
    float field_0;
    Ref<Object_50> field_4;
    u8 unknown_8[0x8];
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(HudGaugeNeedle) == 0x20);
struct BSP {
    u8 model;
    u8 unknown_1[0x3];
    Ref<Object_35> order;
    Ref<Object_36> field_8;
    u8 unknown_C[0x8];
    float count;
    float field_18;
    float field_1C;
    float field_20;
};
static_assert(sizeof(BSP) == 0x24);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct PleaseWaitScreen {
    u8 unknown_0[0x8];
    Ref<GuiWidget> background0c;
    Ref<GuiWidget> progress;
    float field_10;
};
static_assert(sizeof(PleaseWaitScreen) == 0x14);
struct Object_38 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
};
static_assert(sizeof(Object_38) == 0x14);
struct Object_39 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_39) == 0x14);
struct Object_40 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x2];
    u32 field_8;
};
static_assert(sizeof(Object_40) == 0xC);
struct Object_41 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(Object_41) == 0x20);
struct Object_42 {
    Ref<PleaseWaitScreen> pleaseWaitScreen_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_42) == 0x14);
struct HudScoringScreen {
    u8 unknown_0[0x4];
    u8 headerGroup10;
    u8 unknown_5[0x13];
    Ref<GuiListbox> guiListbox_18;
    u8 unknown_1C[0x20];
    Ref<Object_44> field_3C;
    Ref<Object_45> field_40;
};
static_assert(sizeof(HudScoringScreen) == 0x44);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMenu) == 0x4);
#pragma pack(pop)
}
