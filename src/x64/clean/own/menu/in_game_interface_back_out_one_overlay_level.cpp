// by hand: fix_menu, 15.12.2026; the judge: proven
#include "in_game_interface_back_out_one_overlay_level_calls.h"

namespace game::menu_in_game_interface_back_out_one_overlay_level {
namespace {
// 68B470
void InGameInterface_BackOutOneOverlayLevel(InGameInterface* self) {
    const s32 global_E18D1C = g_E18D1C;
    if (global_E18D1C != 0 && g_E18D20 - global_E18D1C >> 2 != 0) {
        if (g_E198C4->field_BC->field_30 != 0) self->field_BC->field_A = 1;
        exe::FrontEndScreens_SetLevel3Set(0);
        exe::GameInputContexts_PushLevel(g_E188A8, 0);
        exe::InGameInterface_RequestSceneForUnit(self, exe::Game_GetControlledVehicle());
    }
    exe::HudBinoculars_Reset(self->hudBinoculars_4C);
    if (self->field_54->field_4 == 0) {
        exe::InGameInterface_RestoreHudScreenSet(self);
        return;
    }
    exe::FrontEndScreens_SetLevel2Set(0);
    exe::GameInputContexts_PushLevel_4D8AE0(g_E188A8, 0);
    exe::InGameInterface_RequestSceneForUnit(self, exe::Game_GetControlledVehicle());
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_InGameInterface_BackOutOneOverlayLevel), "menu_in_game_interface_back_out_one_overlay_level", "InGameInterface_BackOutOneOverlayLevel", GAME_MEMBER(InGameInterface_BackOutOneOverlayLevel)},
};
const bool installed = install(rows);
}  // namespace
}
