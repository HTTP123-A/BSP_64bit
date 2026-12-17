// by hand: fix_network, 15.12.2026; the judge: proven
#include "in_game_interface_restore_hud_screen_set_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_in_game_interface_restore_hud_screen_set {
namespace {
// 68AC30
Object_2* InGameInterface_RestoreHudScreenSet(InGameInterface* self) {
    if (g_E08880 == 0) {
        auto* singleton = exe::SoundRequestQueue_GetSingleton(self);
        singleton->field_1C = 1;
        return singleton;
    }
    auto* child_54 = self->field_54.get();
    if (child_54->field_4 != 0) return child_54;
    exe::InGameInterface_LeaveUnitRequestLevel(self);
    auto* screenConstructed = self->screenConstructed.get();
    screenConstructed->field_EC = screenConstructed->field_1C;
    screenConstructed->field_F0 = g_E188D8;
    exe::FrontEndScreens_SetLevel2Set(76, 57, 68, 41, 73, 0);
    auto* pushLevel = exe::GameInputContexts_PushLevel(g_E188A8, 14, 20, 12, 17, 0);
    return pushLevel;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_InGameInterface_RestoreHudScreenSet), "menu_in_game_interface_restore_hud_screen_set", "InGameInterface_RestoreHudScreenSet", GAME_MEMBER(InGameInterface_RestoreHudScreenSet)},
};
extern "C" const x32::Fn k3a_0068AC30 = GAME_MEMBER(InGameInterface_RestoreHudScreenSet); extern "C" void k3_0068AC30(x32::Cpu& c) { k3a_0068AC30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
