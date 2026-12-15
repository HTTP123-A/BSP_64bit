#pragma once
#include "../auto/auto_support.h"

namespace game::h5d3f20 {
#pragma pack(push, 1)
struct Object_2;
struct GuiScroller;
struct HudPauseScreen;
struct Object_5;
struct HudPauseMultiScreen;
struct Object_7;
struct Object_8;
struct Game;
struct Object_10;
struct MainMenuCommandBar;
struct AutoTest;
struct Object_13;
struct Object_14;

struct Object_2 {
    u8 unknown_0[0xD8];
    Ref<HudPauseScreen> hudPauseScreen_D8;
};
static_assert(sizeof(Object_2) == 0xDC);
struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct HudPauseScreen {
    u8 unknown_0[0x10];
    u8 field_10;
    u8 unknown_11[0x8B];
    GuiScroller scroller;
};
static_assert(sizeof(HudPauseScreen) == 0xA0);
struct Object_5 {
    u8 unknown_0[0x7C];
    u32 field_7C;
    Ref<Object_7> field_80;
    s32 field_84;
};
static_assert(sizeof(Object_5) == 0x88);
struct HudPauseMultiScreen {
    u8 unknown_0[0x14];
    Ref<Object_13> left;
    Ref<Object_14> right;
    u8 unknown_1C[0x8];
    float timer;
};
static_assert(sizeof(HudPauseMultiScreen) == 0x28);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x10];
    u32 field_14;
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Game {
    u8 unknown_0[0x218C];
    u8 paused;
    u8 unknown_218D[0x3];
};
static_assert(sizeof(Game) == 0x2190);
struct Object_10 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_10) == 0x8);
struct MainMenuCommandBar {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenuCommandBar) == 0x4);
struct AutoTest {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AutoTest) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
