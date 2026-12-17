// by hand: fix_menu, 15.12.2026; the judge: proven
#include "main_menu_apply_pending_interface_calls.h"

namespace game::menu_main_menu_apply_pending_interface {
namespace {
// 685820
u8 MainMenu_ApplyPendingInterface(MainMenu* self, s32 arg1, s32 arg2) {
    const bool applyInterfaceRequest = exe::FrontEndManager_ApplyInterfaceRequest(self, arg1, arg2);
    if (!applyInterfaceRequest) return applyInterfaceRequest;
    const s32 value = arg1 - 1;
    s32 value2{};
    s32 value3{};
    switch (value) {
    case 0: {
        value2 = 1;
        exe::FrontEndScreens_SetLevel4Set(value2, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 1: {
        exe::FrontEndScreens_SetLevel4Set(2, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 2: {
        value2 = 3;
        exe::FrontEndScreens_SetLevel4Set(value2, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 3: {
        exe::FrontEndScreens_SetLevel4Set(4, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 4: {
        value3 = 5;
        break;
    }
    case 5: {
        exe::FrontEndScreens_SetLevel4Set(6, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 6: {
        value2 = 7;
        exe::FrontEndScreens_SetLevel4Set(value2, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 7: {
        value3 = 8;
        break;
    }
    case 8: {
        exe::FrontEndScreens_SetLevel4Set(9, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 9: {
        value2 = 10;
        exe::FrontEndScreens_SetLevel4Set(value2, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    case 10: {
        value3 = 11;
        break;
    }
    default: {
        exe::FrontEndScreens_SetLevel4Set(0);
        return 1;
    }
    }
    exe::FrontEndScreens_SetLevel4Set(value3, 0);
    exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MainMenu_ApplyPendingInterface), "menu_main_menu_apply_pending_interface", "MainMenu_ApplyPendingInterface", GAME_MEMBER(MainMenu_ApplyPendingInterface)},
};
const bool installed = install(rows);
}  // namespace
}
