// by hand: fix_network, 15.12.2026; the judge: proven
#include "h687800_calls.h"

namespace game::h687800 {
namespace {
// 687800
u8 MultiMenu_ApplyPendingInterface(MultiMenu* self, s32 arg1, s32 arg2) {
    exe::function_4254B0(kText_GVMultiMenu_SelectInterface_set_s, table_E08CD8[arg1]);
    const bool applyInterfaceRequest = exe::FrontEndManager_ApplyInterfaceRequest(self, arg1, arg2);
    if (!applyInterfaceRequest) return applyInterfaceRequest;
    exe::FrontEndScreens_SetLevel4Set(exe::MultiMenu_MapInterfaceToScreen(arg1), 0);
    exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MultiMenu_ApplyPendingInterface), "auto_network", "MultiMenu_ApplyPendingInterface", GAME_MEMBER(MultiMenu_ApplyPendingInterface)},
};
const bool installed = install(rows);
}  // namespace
}
