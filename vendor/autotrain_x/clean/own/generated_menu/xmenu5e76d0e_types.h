// xmenu5e76d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5e76d0e {
#pragma pack(push, 1)
struct Object_2;
struct XenonSystemManager;
struct MenuPromptScreen;
struct Object_5;
struct Object_7;
struct Object_6;
struct Session;
struct Game;
struct Object_10;
struct Object_11;
struct GuiScroller;
struct MultiMainMenuScreen;
struct GuiWidget;
struct AwardRecord;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct MainMenuCommandBar;
struct MultiModeSelectorScreen;
struct GuiText;
struct GuiManager;
struct MultiModeSelector;
struct GuiListbox;
struct Object_29;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct Object_35;
struct Object_34;
struct FrontEndScreen;
struct InputManager;
struct Object_38;
struct Object_39;
struct Object_40;
struct SizedStoragePool;
struct Object_42;
struct Object_43;
struct SessionBrowserRow;
struct Object_45;
struct MenuManager;

struct Object_2 {
    u8 unknown_0[0x3];
    u32 field_3;
    u8 unknown_7[0x5];
    String field_C;
    String field_14;
};
static_assert(sizeof(Object_2) == 0x1C);
struct XenonSystemManager {
    u8 unknown_0[0x358];
    u32 field_358;
    u32 field_35C;
};
static_assert(sizeof(XenonSystemManager) == 0x360);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_6>> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x10];
    u32 field_14;
    u8 unknown_18[0x4];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x3];
    u8 field_27;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x2];
    u8 field_2C;
    u8 field_2D;
    u8 unknown_2E[0xA];
    s32 field_38;
    u8 unknown_3C[0x30];
    float field_6C;
    u8 unknown_70[0x8];
    u32 field_78;
    u32 field_7C;
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_7) == 0x88);
struct Object_6 {
    u8 unknown_0[0xC];
    Object_7 field_C;
};
static_assert(sizeof(Object_6) == 0x94);
struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Game {
    u8 unknown_0[0x60C];
    u32 field_60C;
    u8 unknown_610[0x88];
    s32 field_698;
    s32 field_69C;
    u8 unknown_6A0[0x8];
    u8 field_6A8;
    u8 unknown_6A9[0x93];
    u32 field_73C;
    u32 field_740;
    u8 unknown_744[0x17AC];
    Session session;
    u8 unknown_1EF4[0xFC];
    Object_7 onlineName;
    u8 unknown_2078[0x114];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_10 {
    u8 unknown_0[0x48];
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_10) == 0x50);
struct Object_11 {
    u8 unknown_0[0x59];
    u8 field_59;
    u8 unknown_5A[0x2];
};
static_assert(sizeof(Object_11) == 0x5C);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MultiMainMenuScreen {
    u8 unknown_0[0x10];
    s32 achievementRows;
    Ref<Object_17> field_14;
    Ref<Object_18> field_18;
    u8 unknown_1C[0x4];
    Ref<Object_21> modeList;
    Ref<Object_21> innerList;
    u8 unknown_28[0x14];
    Ref<GuiText> guiText_3C;
    Ref<GuiText> guiText_40;
    u8 unknown_44[0x10];
    Ref<GuiWidget> selectionF4;
    Ref<GuiWidget> guiWidget_58;
    u8 unknown_5C[0x4];
    GuiScroller field_60;
    u8 unknown_64[0x8];
    GuiScroller scroller;
    u8 unknown_70[0x50];
    Ref<GuiWidget> guiWidget_C0;
    u8 unknown_C4[0x4];
    Ref<GuiWidget> guiWidget_C8;
    u8 unknown_CC[0x4];
    Ref<GuiWidget> guiWidget_D0;
    Ref<Object_42> field_D4;
    s32 achievements;
    Ref<GuiWidget> firstIcon;
    s32 field_E0;
    s32 field_E4;
    Ref<GuiWidget> guiWidget_E8;
    u8 unknown_EC[0x4];
    float field_F0;
};
static_assert(sizeof(MultiMainMenuScreen) == 0xF4);
struct GuiWidget {
    u8 unknown_0[0x76];
    u8 field_76;
    u8 unknown_77[0x79];
    Ref<Object_17> field_F0;
};
static_assert(sizeof(GuiWidget) == 0xF4);
struct AwardRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardRecord) == 0x4);
struct Object_15 {
    float field_0;
    float field_4;
    u32 field_8;
    u8 unknown_C[0x8];
    AwardRecord field_14;
    u8 unknown_18[0x8];
    AwardRecord field_20;
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_17 {
    u8 field_0;
    u8 unknown_1[0x76];
    u8 field_77;
};
static_assert(sizeof(Object_17) == 0x78);
struct Object_18 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_18) == 0x78);
struct Object_19 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(Object_21) == 0x78);
struct Object_22 {
    u8 unknown_0[0x19];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_22) == 0x1C);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct MultiModeSelectorScreen {
    s32 base;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
    Ref<Object_30> field_10;
    Ref<Object_43> field_14;
    Ref<Object_43> field_18;
    Ref<Object_43> field_1C;
    Ref<GuiText> guiText_20;
    Ref<GuiText> guiText_24;
    Ref<GuiText> guiText_28;
    u8 unknown_2C[0x4];
    GuiScroller field_30;
    GuiScroller field_34;
    u8 unknown_38[0x40];
    u8 field_78;
    u8 unknown_79[0x17];
    Ref<GuiText> guiText_90;
    u8 unknown_94[0xC];
    Ref<GuiListbox> guiListbox_A0;
    Ref<GuiText> guiText_A4;
    Ref<GuiText> guiText_A8;
    Ref<SessionBrowserRow> sessionBrowserRow_AC;
    u8 unknown_B0[0x10];
    Ref<GuiText> guiText_C0;
    Ref<GuiText> guiText_C4;
    Ref<GuiText> guiText_C8;
    Ref<GuiText> guiText_CC;
    Ref<Object_32> field_D0;
    u8 field_D4;
    u8 unknown_D5[0x3];
    Ref<Object_45> field_D8;
    s32 field_DC;
    u8 field_E0;
    u8 unknown_E1[0x3];
    s32 field_E4;
    s32 field_E8;
    s32 field_EC;
    s32 field_F0;
    s32 field_F4;
    s32 field_F8;
    float field_FC;
};
static_assert(sizeof(MultiModeSelectorScreen) == 0x100);
struct GuiText {
    u8 unknown_0[0x77];
    u8 field_77;
    u8 unknown_78[0x5C];
    u8 hovered;
    u8 unknown_D5[0x1B];
    Ref<u8> field_F0;
};
static_assert(sizeof(GuiText) == 0xF4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct MultiModeSelector {
    u8 unknown_0[0xF8];
    s32 field_F8;
};
static_assert(sizeof(MultiModeSelector) == 0xFC);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_29) == 0x8);
struct Object_30 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_30) == 0x1C);
struct Object_31 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_31) == 0x50);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x5C];
    Ref<Object_34> field_5C;
};
static_assert(sizeof(Object_33) == 0x60);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_35) == 0xC);
struct Object_34 {
    u8 unknown_0[0x24];
    Object_35 field_24;
};
static_assert(sizeof(Object_34) == 0x30);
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
struct Object_38 {
    u8 field_0;
};
static_assert(sizeof(Object_38) == 0x1);
struct Object_39 {
    Ref<GuiText> guiText_0;
    String field_4;
};
static_assert(sizeof(Object_39) == 0xC);
struct Object_40 {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0xCF2AFB];
    u8 field_CF2B00;
    u8 unknown_CF2B01[0x3];
};
static_assert(sizeof(Object_40) == 0xCF2B04);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_42 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_42) == 0x4);
struct Object_43 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_43) == 0x4);
struct SessionBrowserRow {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionBrowserRow) == 0x4);
struct Object_45 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_45) == 0x4);
struct MenuManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuManager) == 0x4);
#pragma pack(pop)
}
