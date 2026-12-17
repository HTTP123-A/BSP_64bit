// by hand: fix_menu, 15.12.2026; the judge: proven
#include "front_end_screens_set_level_2set_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_front_end_screens_set_level_2set {
namespace {
// 4F85D0
void FrontEndScreens_SetLevel2Set(s32) {                                  // a list of screens, closed by 0
    Vector<s32> screens{};
    for (const s32* screen = &argumentObject<s32>(1); *screen != 0; ++screen) {
        const s32 added = *screen;
        exe::function_4F8480(&screens, &added);
    }
    g_E18CDC = 1;
    exe::function_4F81D0(game::exe::var::data::data_E18D08, &screens);
    exe::FrontEndScreens_RecomputeRequests();
    if (screens.first) exe::free(screens.first);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::frontEndScreens::setLevel2Set), "menu_front_end_screens_set_level_2set", "FrontEndScreens_SetLevel2Set", GAME_CDECL(FrontEndScreens_SetLevel2Set)},
};
extern "C" const x32::Fn k3a_004F85D0 = GAME_CDECL(FrontEndScreens_SetLevel2Set); extern "C" void k3_004F85D0(x32::Cpu& c) { k3a_004F85D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
