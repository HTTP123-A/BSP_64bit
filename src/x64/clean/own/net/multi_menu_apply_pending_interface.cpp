// by hand: fix_network, 15.12.2026; the judge: proven
#include "multi_menu_apply_pending_interface_calls.h"

namespace game::net_multi_menu_apply_pending_interface {
namespace {
// 687800
u8 MultiMenu_ApplyPendingInterface(MultiMenu* self, s32 arg1, s32 arg2) {
    exe::function_4254B0(game::exe::var::text::GVMultiMenu_SelectInterface_set_s, table_E08CD8[arg1]);
    const bool applyInterfaceRequest = exe::FrontEndManager_ApplyInterfaceRequest(self, arg1, arg2);
    if (!applyInterfaceRequest) return applyInterfaceRequest;
    exe::FrontEndScreens_SetLevel4Set(exe::MultiMenu_MapInterfaceToScreen(arg1), 0);
    exe::GameInputContexts_SetLevel4Set(g_E188A8, 1, 0);
    return 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::MultiMenu_ApplyPendingInterface), "net_multi_menu_apply_pending_interface", "MultiMenu_ApplyPendingInterface", GAME_MEMBER(MultiMenu_ApplyPendingInterface)},
};
const bool installed = install(rows);
}  // namespace
}
