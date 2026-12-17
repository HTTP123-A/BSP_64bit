// by hand: fix_menu, 15.12.2026; the judge: proven
#include "in_game_interface_collapse_level_3when_spectatin_calls.h"

namespace game::menu_in_game_interface_collapse_level_3when_spectatin {
namespace {
// 68B3F0
void InGameInterface_CollapseLevel3WhenSpectating(InGameInterface* self) {
    if (exe::function_6529E0(self->field_BC)) {
        g_E198C4->field_BC->field_30 = 0;
        const s32 global_E18D1C = g_E18D1C;
        if (global_E18D1C != 0 && g_E18D20 - global_E18D1C >> 2 != 0) {
            if (g_E198C4->field_BC->field_30 != 0) self->field_BC->field_A = 1;
            exe::FrontEndScreens_SetLevel3Set(0);
            exe::GameInputContexts_PushLevel(g_E188A8, 0);
            exe::InGameInterface_RequestSceneForUnit(self, exe::Game_GetControlledVehicle());
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_InGameInterface_CollapseLevel3WhenSpectating), "menu_in_game_interface_collapse_level_3when_spectatin", "InGameInterface_CollapseLevel3WhenSpectating", GAME_MEMBER(InGameInterface_CollapseLevel3WhenSpectating)},
};
const bool installed = install(rows);
}  // namespace
}
