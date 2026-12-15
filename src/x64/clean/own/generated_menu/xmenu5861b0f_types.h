// xmenu5861b0f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5861b0f {
#pragma pack(push, 1)
struct GuiScroller;
struct MainMenuListLayout;
struct MainMenuTextLayout;
struct MainMenuScreen;
struct GuiWidget;
struct GuiManager;
struct Object_8;
struct Object_9;
struct Object_10;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct MainMenuListLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuListLayout) == 0x4);
struct MainMenuTextLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuTextLayout) == 0x4);
struct MainMenuScreen {
    u8 unknown_0[0x8];
    u32 listListener;
    u8 unknown_C[0x34];
    u32 pageListener;
    u8 unknown_44[0xD0];
    Ref<GuiWidget> guiWidget_114;
    Ref<GuiWidget> guiWidget_118;
    float mapSize;
    float field_120;
    float mapPosition;
    float field_128;
    float field_12C;
    u8 unknown_130[0x88];
    Ref<GuiWidget> list;
    Ref<GuiWidget> guiWidget_1BC;
    Ref<GuiWidget> guiWidget_1C0;
    u8 unknown_1C4[0x4];
    Ref<GuiWidget> guiWidget_1C8;
    Ref<GuiWidget> guiWidget_1CC;
    Ref<GuiWidget> guiWidget_1D0;
    GuiScroller field_1D4;
    u8 unknown_1D8[0x58];
    Ref<GuiWidget> guiWidget_230;
    Ref<GuiWidget> guiWidget_234;
    Ref<GuiWidget> rowTemplate;
    Ref<GuiWidget> guiWidget_23C;
    Ref<GuiWidget> guiWidget_240;
    Ref<GuiWidget> guiWidget_244;
    Ref<GuiWidget> guiWidget_248;
    Ref<GuiWidget> upperText;
    Ref<GuiWidget> guiWidget_250;
    Ref<GuiWidget> guiWidget_254;
    Ref<GuiWidget> middleText;
    Ref<GuiWidget> lowerText;
    s32 field_260;
    s32 field_264;
    s32 field_268;
    s32 field_26C;
    s32 field_270;
    s32 field_274;
    s32 field_278;
    s32 field_27C;
    u8 unknown_280[0x14];
    Ref<GuiWidget> guiWidget_294;
    u8 unknown_298[0x58];
    Ref<GuiWidget> guiWidget_2F0;
    Ref<GuiWidget> guiWidget_2F4;
    Ref<GuiWidget> guiWidget_2F8;
    Ref<GuiWidget> guiWidget_2FC;
    Ref<GuiWidget> guiWidget_300;
    Ref<GuiWidget> guiWidget_304;
    Ref<GuiWidget> guiWidget_308;
    Ref<GuiWidget> guiWidget_30C;
    Ref<GuiWidget> guiWidget_310;
    Ref<GuiWidget> guiWidget_314;
    Ref<GuiWidget> guiWidget_318;
    Ref<GuiWidget> guiWidget_31C;
    Ref<GuiWidget> guiWidget_320;
    Ref<GuiWidget> guiWidget_324;
    Ref<GuiWidget> map;
    Ref<GuiWidget> guiWidget_32C;
    s32 mapFrame;
    Ref<GuiWidget> guiWidget_334;
    Ref<GuiWidget> mapOverlay;
    Ref<GuiWidget> guiWidget_33C;
    Ref<GuiWidget> guiWidget_340;
    Ref<GuiWidget> guiWidget_344;
    Ref<GuiWidget> guiWidget_348;
    Ref<GuiWidget> guiWidget_34C;
    Ref<GuiWidget> guiWidget_350;
    GuiScroller field_354;
    u8 unknown_358[0x58];
    Ref<GuiWidget> guiWidget_3B0;
    Ref<GuiWidget> guiWidget_3B4;
    Ref<GuiWidget> guiWidget_3B8;
    Ref<GuiWidget> guiWidget_3BC;
    Ref<GuiWidget> guiWidget_3C0;
    MainMenuListLayout listScreen;
    u8 unknown_3C8[0x4C];
    MainMenuTextLayout textScreen;
    u8 unknown_418[0x58];
    Ref<GuiWidget> hiddenWidget;
    u8 unknown_474[0xE4];
    float listPosition;
    float field_55C;
    float field_560;
    u8 unknown_564[0x4];
    Ref<GuiWidget> guiWidget_568;
};
static_assert(sizeof(MainMenuScreen) == 0x56C);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
#pragma pack(pop)
}
