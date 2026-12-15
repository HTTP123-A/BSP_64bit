#pragma once
#include "../auto/auto_support.h"

namespace game::h585810 {
#pragma pack(push, 1)
struct MainMenu;
struct XenonSystemManager;
struct MenuPromptScreen;

struct MainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenu) == 0x4);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct MenuPromptScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MenuPromptScreen) == 0x4);
#pragma pack(pop)
}
