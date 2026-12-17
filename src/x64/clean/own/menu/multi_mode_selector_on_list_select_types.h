#pragma once
#include "../auto/auto_support.h"

namespace game::menu_multi_mode_selector_on_list_select {
#pragma pack(push, 1)
struct MultiModeSelectorScreen;
struct GuiListbox;
struct MultiMenu;
struct MultiModeSelector;

struct MultiModeSelectorScreen {
    u8 unknown_0[0xEC];
    s32 selected;
};
static_assert(sizeof(MultiModeSelectorScreen) == 0xF0);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct MultiMenu {
    u8 unknown_0[0x20];
    s32 board;
};
static_assert(sizeof(MultiMenu) == 0x24);
struct MultiModeSelector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MultiModeSelector) == 0x4);
#pragma pack(pop)
}
