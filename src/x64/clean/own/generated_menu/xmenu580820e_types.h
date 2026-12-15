// xmenu580820e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu580820e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct Object_4;
struct MainMenu;
struct GuiWidget;
struct Object_6;
struct Object_7;
struct Object_9;
struct GuiScroller;
struct Object_11;
struct MainMenuScreen;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct GuiText;
struct MainMenuCommandBar;
struct Object_27;
struct Object_28;
struct MenuPromptScreen;
struct Object_30;
struct Object_31;
struct SoundManager;
struct Object_33;
struct Object_34;
struct Object_35;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct GuiMovie;
struct MultiMainMenu;
struct MoviePlayer;
struct Object_44;
struct SoundSampleCache;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct MainMenu {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x34];
    u32 field_40;
    u8 unknown_44[0x174];
    Ref<GuiWidget> guiWidget_1B8;
    u8 unknown_1BC[0x7C];
    Ref<GuiWidget> guiWidget_238;
    u8 unknown_23C[0x8];
    Ref<Object_36> field_244;
    Ref<Object_37> field_248;
    u8 unknown_24C[0x34];
    Object_2 field_280;
    u8 unknown_28C[0x8];
    Ref<GuiWidget> guiWidget_294;
    Object_3 field_298;
    Object_4 field_2A4;
    u8 unknown_2B0[0x8];
    Ref<Object_17> field_2B8;
    Ref<Object_18> field_2BC;
    Ref<Object_19> field_2C0;
    u8 field_2C4;
    u8 unknown_2C5[0x3];
    Ref<Object_16> field_2C8;
    u8 unknown_2CC[0x24];
    Ref<Object_38> field_2F0;
    u8 unknown_2F4[0xE8];
    Ref<Object_39> field_3DC;
    u8 unknown_3E0[0x3C];
    Ref<Object_40> field_41C;
    u8 unknown_420[0x138];
    float field_558;
    float field_55C;
    float field_560;
};
static_assert(sizeof(MainMenu) == 0x564);
struct GuiWidget {
    u8 unknown_0[0x14A];
    u8 field_14A;
    u8 unknown_14B[0x1];
};
static_assert(sizeof(GuiWidget) == 0x14C);
struct Object_6 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_9 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct GuiScroller {
    float field_0;
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<float> field_4;
    u8 unknown_8[0x8];
};
static_assert(sizeof(Object_11) == 0x10);
struct MainMenuScreen {
    u8 unknown_0[0x44];
    s32 items_44[46];
    Object_9 field_FC;
    u8 unknown_110[0x20];
    float zoom;
    Object_11 mapPoints[6];
    GuiScroller field_194;
    float field_198;
    u8 unknown_19C[0x8];
    float field_1A4;
    float field_1A8;
    float inputWidget;
    u8 unknown_1B0[0x2C];
    u8 field_1DC;
    u8 unknown_1DD[0x17];
    s32 field_1F4;
    u8 unknown_1F8[0xF0];
    Ref<GuiWidget> guiWidget_2E8;
    u8 unknown_2EC[0x1C];
    s32 field_308;
    s32 field_30C;
    u8 unknown_310[0x4];
    GuiScroller field_314;
    u8 unknown_318[0x28];
    Ref<GuiMovie> guiMovie_340;
    u8 unknown_344[0x18];
    u8 field_35C;
    u8 unknown_35D[0x17];
    s32 field_374;
    u8 unknown_378[0x1A0];
    float field_518;
    float field_51C;
    float field_520;
    u8 unknown_524[0x4];
    s32 field_528;
    u8 field_52C;
    u8 unknown_52D[0x43];
    Ref<Object_14> previews;
    Ref<Object_13> field_574;
};
static_assert(sizeof(MainMenuScreen) == 0x578);
struct Object_12 {
    u8 unknown_0[0xD4];
    u8 field_D4;
    u8 unknown_D5[0x1B];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_12) == 0xF4);
struct Object_13 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    float field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_21> field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    Ref<Object_23> field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct GuiText {
    u8 unknown_0[0xD8];
    s32 field_D8;
};
static_assert(sizeof(GuiText) == 0xDC);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct Object_27 {
    u8 unknown_0[0x40];
    Ref<Object_28> field_40;
    Ref<MultiMainMenu> multiMainMenu_44;
};
static_assert(sizeof(Object_27) == 0x48);
struct Object_28 {
    u8 unknown_0[0xF4];
    s32 field_F4;
};
static_assert(sizeof(Object_28) == 0xF8);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
struct Object_33 {
    u8 unknown_0[0x58];
    Ref<Object_34> field_58;
};
static_assert(sizeof(Object_33) == 0x5C);
struct Object_34 {
    u8 unknown_0[0x570];
    s32 field_570;
    Ref<Object_35> field_574;
};
static_assert(sizeof(Object_34) == 0x578);
struct Object_35 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Object_36 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_36) == 0x4);
struct Object_37 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_37) == 0x4);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_39) == 0x4);
struct Object_40 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_40) == 0x4);
struct GuiMovie {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiMovie) == 0x4);
struct MultiMainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiMainMenu) == 0x4);
struct MoviePlayer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MoviePlayer) == 0x4);
struct Object_44 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_44) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
#pragma pack(pop)
}
