// xmenu5efba0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5efba0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct MenuPromptScreen;
struct OptionsScreen;
struct GuiManager;
struct GuiWidget;
struct Object_9;
struct Object_10;
struct Game;
struct Object_12;
struct MainMenuCommandBar;
struct Object_14;

struct Object_1 {
    Ref<Object_3> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_1) == 0x8);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
struct OptionsScreen {
    u8 unknown_0[0x78];
    u8 field_78;
    u8 unknown_79[0x3];
    s32 children;
    s32 field_80;
    u8 unknown_84[0x4];
    s32 list;
    u8 unknown_8C[0x1C];
    s32 field_A8;
    u8 unknown_AC[0x1B0];
    u8 field_25C;
    u8 unknown_25D[0x3];
};
static_assert(sizeof(OptionsScreen) == 0x260);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct Object_9 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0xD8];
    Ref<Object_12> field_D8;
};
static_assert(sizeof(Object_10) == 0xDC);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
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
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
