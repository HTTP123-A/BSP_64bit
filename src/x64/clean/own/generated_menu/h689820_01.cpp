// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h689820_calls.h"

namespace game::h689820 {
namespace {
// 689820
u8 OptionsMenu_ApplyPendingInterface(OptionsMenu* self, s32 arg1, s32 arg2) {
    const bool applyInterfaceRequest = exe::FrontEndManager_ApplyInterfaceRequest(self, arg1, arg2);
    if (!applyInterfaceRequest) return applyInterfaceRequest;
    const s32 value = arg1 - 12;
    if (arg1 == 12) {
        exe::FrontEndScreens_SetLevel4Set(13, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    const s32 value2 = value - 1;
    if (value == 1) {
        exe::FrontEndScreens_SetLevel4Set(14, 0);
        exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
        return 1;
    }
    if (value2 != 1) {
        exe::FrontEndScreens_SetLevel4Set(0);
        return 1;
    }
    exe::FrontEndScreens_SetLevel4Set(15, 0);
    exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::OptionsMenu_ApplyPendingInterface), "auto_menu", "OptionsMenu_ApplyPendingInterface", GAME_MEMBER(OptionsMenu_ApplyPendingInterface)},
};
const bool installed = install(rows);
}  // namespace
}
