// by hand: fix_network, 15.12.2026; the judge: proven
#include "multi_session_browser_screen_layout_filter_rows_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_multi_session_browser_screen_layout_filter_rows {
namespace {
// 568930
void MultiSessionBrowserScreen_LayoutFilterRows(MultiSessionBrowserScreen* self) {
    auto* object = &self->field_54;
    float x = 0.075f;
    s32 value = 0;
    s32 value2 = 0;
    Vec3 place{};
    do {
        auto* localPosition = exe::GuiWidget_GetLocalPosition(self->guiWidget_F4);
        auto* guiWidget_0 = object->guiWidget_0.get();
        place.x = *localPosition;
        place.y = x;
        place.z = 0.0f;
        exe::GuiWidget_SetLocalPositionAndBounds(guiWidget_0, &place);
        x = self->refreshIn + x;
        value2 = callVirtual<bool>(object->guiWidget_0.get(), 14 /* IsVisible */) ? value : value2;
        ++value;
        object = advance(object, 4);
    } while (value < 9);
    const float x2 = float((value2 + 1) * double(self->refreshIn) + 1.0 / 90.0);
    if (x2 == self->field_240) return;
    auto* guiScroller = &self->field_12C;
    self->field_240 = x2;
    exe::GuiScroller_AttachContent(guiScroller, 0);
    auto* size = exe::GuiWidget_GetSize(self->sessionTabOn);
    exe::GuiScroller_SetScrollRange(guiScroller, self->field_240 - size->field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_LayoutFilterRows), "net_multi_session_browser_screen_layout_filter_rows", "MultiSessionBrowserScreen_LayoutFilterRows", GAME_MEMBER(MultiSessionBrowserScreen_LayoutFilterRows)},
};
extern "C" const x32::Fn k3a_00568930 = GAME_MEMBER(MultiSessionBrowserScreen_LayoutFilterRows); extern "C" void k3_00568930(x32::Cpu& c) { k3a_00568930(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
