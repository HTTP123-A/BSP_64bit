// by hand: fix_menu, 15.12.2026; the judge: proven
#include "gui_scroller_sync_thumb_position_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_gui_scroller_sync_thumb_position {
namespace {
// 683440
void GuiScroller_SyncThumbPosition(GuiScroller* self) {
    const float x_C = self->field_C;
    if (x_C != 0.0f) {
        auto* guiWidget_28 = self->guiWidget_28.get();
        if (guiWidget_28) {
            Object_2 local{};
            local.field_10 = float(double(self->field_1C) / x_C * self->field_2C);
            local.field_0 = self->field_34 - 0.0f;
            local.field_4 = self->field_38 - local.field_10;
            local.field_8 = self->field_3C - 0.0f;
            exe::GuiWidget_SetResolvedPosition(guiWidget_28, &local);
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_GuiScroller_SyncThumbPosition), "menu_gui_scroller_sync_thumb_position", "GuiScroller_SyncThumbPosition", GAME_MEMBER(GuiScroller_SyncThumbPosition)},
};
extern "C" const x32::Fn k3a_00683440 = GAME_MEMBER(GuiScroller_SyncThumbPosition); extern "C" void k3_00683440(x32::Cpu& c) { k3a_00683440(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
