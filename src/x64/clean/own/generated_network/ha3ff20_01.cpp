// by hand: fix_network, 15.12.2026; the judge: weak
#include "ha3ff20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
extern "C" const x32::Fn k3a_00A3FF20 = GAME_STDCALL(XLiveSystem_GetTitleUpdatePath); extern "C" void k3_00A3FF20(x32::Cpu& c) { k3a_00A3FF20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
