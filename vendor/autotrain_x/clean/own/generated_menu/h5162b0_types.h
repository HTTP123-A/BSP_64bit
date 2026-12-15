#pragma once
#include "../auto/auto_support.h"

namespace game::h5162b0 {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct TacticalLibraryView;
struct Object_5;
struct TacticalLibraryScreen;
struct LoadingQueue;
struct GuiManager;
struct FrontEnd;
struct Object_10;
struct Object_11;
struct AutoTest;
struct Object_13;
struct GuiWidget;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct MainMenuCommandBar;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct GuiListbox;
struct Object_30;
struct Object_31;
struct Object_32;
struct Object_33;
struct SoundStream;
struct MainMenu;
struct MoviePlayer;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    Ref<GuiWidget> guiWidget_0;
    u32 field_4;
    u8 unknown_8[0x98];
    Ref<GuiWidget> guiWidget_A0;
};
static_assert(sizeof(Object_3) == 0xA4);
struct TacticalLibraryView {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TacticalLibraryView) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_17> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct TacticalLibraryScreen {
    u8 unknown_0[0x8C];
    float field_8C;
    s32 viewMode;
    s32 view;
    u8 unknown_98[0x20];
    Ref<Object_22> listbox;
    u8 unknown_BC[0x8];
    Ref<GuiListbox> guiListbox_C4;
    u8 unknown_C8[0x4];
    GuiScroller scroller;
    u8 unknown_D0[0x68];
    s32 orderState[40];
    Object_3 orderWidgets;
    u8 unknown_27C[0x1B8];
    TacticalLibraryView field_434;
    float field_438;
    u8 unknown_43C[0x20];
    Object_5 battleSides;
    u8 unknown_468[0x8];
    s32 field_470;
    s32 field_474;
    u8 unknown_478[0x90];
    Ref<Object_30> field_508;
    Ref<Object_31> field_50C;
    Ref<Object_32> field_510;
    u8 unknown_514[0x8C];
    Ref<Object_25> field_5A0;
    Ref<Object_25> field_5A4;
    Ref<Object_25> field_5A8;
    u8 unknown_5AC[0x8];
    float field_5B4;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5B8);
struct LoadingQueue {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LoadingQueue) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct FrontEnd {
    u8 unknown_0[0x730];
    s32 field_730;
    s32 field_734;
    u8 unknown_738[0x1194];
    Ref<Object_33> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(FrontEnd) == 0x18F0);
struct Object_10 {
    u8 unknown_0[0x5C];
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(Object_10) == 0x64);
struct Object_11 {
    u8 unknown_0[0x50];
    Ref<SoundStream> soundStream_50;
    u8 unknown_54[0x4];
    Ref<MainMenu> mainMenu_58;
};
static_assert(sizeof(Object_11) == 0x5C);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct Object_13 {
    u8 unknown_0[0x88];
    s32 field_88;
};
static_assert(sizeof(Object_13) == 0x8C);
struct GuiWidget {
    u32 table;
    u8 unknown_4[0xD4];
    s32 field_D8;
};
static_assert(sizeof(GuiWidget) == 0xDC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_15 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0xB];
    Object_16 field_18;
};
static_assert(sizeof(Object_15) == 0x24);
struct Object_17 {
    u8 unknown_0[0xC];
    u8 items_C[1];
    u8 unknown_D[0x3];
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_22 {
    u8 unknown_0[0x85];
    u8 field_85;
    u8 unknown_86[0x2];
};
static_assert(sizeof(Object_22) == 0x88);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_26) == 0x4C);
struct Object_27 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_27) == 0x4C);
struct Object_28 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_28) == 0x4C);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
struct Object_33 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_33) == 0x2C);
struct SoundStream {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundStream) == 0x4);
struct MainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenu) == 0x4);
struct MoviePlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MoviePlayer) == 0x4);
#pragma pack(pop)
}
