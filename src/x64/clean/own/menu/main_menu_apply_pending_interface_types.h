#pragma once
#include "../auto/auto_support.h"

namespace game::menu_main_menu_apply_pending_interface {
#pragma pack(push, 1)
struct MainMenu;

struct MainMenu {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MainMenu) == 0x4);
#pragma pack(pop)
}
