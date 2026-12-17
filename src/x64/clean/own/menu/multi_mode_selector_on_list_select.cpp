// by hand: fix_menu, 15.12.2026; the judge: proven
#include "multi_mode_selector_on_list_select_calls.h"

namespace game::menu_multi_mode_selector_on_list_select {
namespace {
// 5EC990
void MultiModeSelector_OnListSelect(MultiModeSelectorScreen* self, u32, GuiListbox* list) {
    if (g_E198B4->board != 16) return;
    g_E19614 = exe::GuiListbox_GetSelectedIndex(list);
    if (g_E19614 > 5) return;
    if (g_E19610 == 0) {
        exe::Session_SetModeHost(g_E188A8 + 7920);
        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 20);
    }
    else if (g_E19610 == 1) {
        exe::MultiModeSelectorScreen_SetCustomMode(advance(self, -8), 1);
    }
    else if (g_E19610 == 2) {
        exe::Session_SetMode(g_E188A8 + 7920, 2);
        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 26);
    }
    constexpr s32 modes[] = {5, 6, 7, 4, 3, -1};
    const s32 mode = u32(g_E19614) <= 5 ? modes[g_E19614] : 0;
    self->selected = exe::GuiListbox_GetSelectedIndex(list);
    exe::MultiModeSelector_SetMode(mode);
    exe::function_5662F0(mode);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MultiModeSelector_OnListSelect), "menu_multi_mode_selector_on_list_select", "MultiModeSelector_OnListSelect", GAME_MEMBER(MultiModeSelector_OnListSelect)},
};
const bool installed = install(rows);
}  // namespace
}
