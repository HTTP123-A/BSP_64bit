// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha3ff20_calls.h"

namespace game::ha3ff20 {
namespace {
// A3FF20
bool XLiveSystem_GetTitleUpdatePath(String* path) {
    XLiveUpdateInformation update{};
    update.size = sizeof(update);
    if (exe::XLiveGetUpdateInformation(&update) < 0 || update.systemUpdate != 0) return false;
    OwnedString narrow;
    exe::NativeString_ConstructFromWideLowBytes(&narrow, update.downloadPath);
    path->assign(narrow);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_XLiveSystem_GetTitleUpdatePath), "auto_network", "XLiveSystem_GetTitleUpdatePath", GAME_STDCALL(XLiveSystem_GetTitleUpdatePath)},
};
const bool installed = install(rows);
}  // namespace
}
