// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h4f8670_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h4f8670 {
namespace {
// 4F8670
void FrontEndScreens_SetLevel3Set(s32) {                                  // a list of screens, closed by 0
    Vector<s32> screens{};
    for (const s32* screen = &argumentObject<s32>(1); *screen != 0; ++screen) {
        const s32 added = *screen;
        exe::function_4F8480(&screens, &added);
    }
    g_E18CDC = 1;
    exe::function_4F81D0(game::exe::var::screens::level3List, &screens);
    exe::FrontEndScreens_RecomputeRequests();
    if (screens.first) exe::free(screens.first);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::screens::showOnLevel3), "auto_menu", "FrontEndScreens_SetLevel3Set", GAME_CDECL(FrontEndScreens_SetLevel3Set)},
};
extern "C" const x32::Fn k3a_004F8670 = GAME_CDECL(FrontEndScreens_SetLevel3Set); extern "C" void k3_004F8670(x32::Cpu& c) { k3a_004F8670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
