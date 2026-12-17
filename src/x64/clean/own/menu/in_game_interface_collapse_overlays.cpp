// by hand: fix_menu, 15.12.2026; the judge: proven
#include "in_game_interface_collapse_overlays_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_in_game_interface_collapse_overlays {
namespace {
// 68AB80
void InGameInterface_CollapseOverlays(InGameInterface* self, s32 clearLevel2, s32 runExtraHook) {
    const s32 global_E18D1C = g_E18D1C;
    if (global_E18D1C != 0 && g_E18D20 - global_E18D1C >> 2 != 0) {
        if (g_E198C4->field_BC->field_30 != 0) self->field_BC->field_A = 1;
        exe::FrontEndScreens_SetLevel3Set(0);
        exe::GameInputContexts_PushLevel(g_E188A8, 0);
        exe::InGameInterface_RequestSceneForUnit(self, exe::Game_GetControlledVehicle());
    }
    if (u8(runExtraHook) != 0) exe::HudBinoculars_Reset(self->hudBinoculars_4C);
    if (u8(clearLevel2) != 0 && self->field_54->field_4 != 0) {
        exe::FrontEndScreens_SetLevel2Set(0);
        exe::GameInputContexts_PushLevel_4D8AE0(g_E188A8, 0);
        exe::InGameInterface_RequestSceneForUnit(self, exe::Game_GetControlledVehicle());
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::collapseOverlays), "menu_in_game_interface_collapse_overlays", "InGameInterface_CollapseOverlays", GAME_MEMBER(InGameInterface_CollapseOverlays)},
};
extern "C" const x32::Fn k3a_0068AB80 = GAME_MEMBER(InGameInterface_CollapseOverlays); extern "C" void k3_0068AB80(x32::Cpu& c) { k3a_0068AB80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
