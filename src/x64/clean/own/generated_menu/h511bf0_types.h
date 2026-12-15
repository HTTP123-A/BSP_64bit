#pragma once
#include "../auto/auto_support.h"

namespace game::h511bf0 {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct TacticalLibraryScreen;
struct BattleSide;
struct GuiWidget;
struct Object_8;
struct TextContext;
struct MainMenuCommandBar;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct BattleSide {
    s32 field_0;
    u8 unknown_4[0xC];
    String kind;
    u32 pages;
    s32 firstPage;
    s32 lastPage;
    u8 unknown_24[0x8];
};
static_assert(sizeof(BattleSide) == 0x2C);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<BattleSide> first;
};
static_assert(sizeof(Object_3) == 0x8);
struct TacticalLibraryScreen {
    u8 unknown_0[0x94];
    s32 view;
    u8 unknown_98[0x10];
    Ref<TextContext> textContext_A8;
    u8 unknown_AC[0x20];
    GuiScroller scroller;
    u8 unknown_D0[0x64];
    s32 field_134;
    s32 orderState[162];
    s32 side;
    u32 field_3C4;
    u8 unknown_3C8[0xC];
    u32 field_3D4;
    u8 unknown_3D8[0xC];
    u32 entries;
    u8 unknown_3E8[0xC];
    u32 field_3F4;
    u8 unknown_3F8[0xC];
    u32 field_404;
    u8 unknown_408[0xC];
    u32 noseArt;
    u8 unknown_418[0x1C];
    s32 field_434;
    float field_438;
    u8 unknown_43C[0x8];
    u32 field_444;
    u8 unknown_448[0x14];
    Object_3 battleSides;
    u8 unknown_464[0xF4];
    s32 field_558;
    s32 field_55C;
    u8 unknown_560[0x4C];
    Ref<GuiWidget> guiWidget_5AC;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x5B0);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct TextContext {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TextContext) == 0x4);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
#pragma pack(pop)
}
