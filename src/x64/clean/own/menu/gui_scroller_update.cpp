// by hand: fix_menu, 15.12.2026; the judge: proven
#include "gui_scroller_update_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_gui_scroller_update {
namespace {
// 683820
// to polish: block left with break
void GuiScroller_Update(GuiScroller* self, s32 arg1) {
    Object_2 local{};
    GuiWidget* guiWidget_0{};
    do {
        s32 value_20{};
        s32 value{};
        if (self->field_59 != 0 && self->field_58 == 0) {
            auto* singleton = exe::InputManager_GetSingleton(self);
            float x_36B4 = singleton->field_4->field_36B4;
            if (x_36B4 == 0.0f) {
                auto* singleton2 = exe::InputManager_GetSingleton(0);
                auto* child_4 = singleton2->field_4.get();
                x_36B4 = child_4->field_3714;
            }
            bool leave{};
            bool leave2{};
            do {
                leave = false;
                leave2 = false;
                if (u8(arg1) != 0) {
                    if (x_36B4 != 0.0f) break;
                    auto* provisional = exe::InputBackend_GetDeviceByClassAndIndex_Provisional(g_F8BBF4, 1, 0);
                    if (provisional) x_36B4 = callVirtualFloat(provisional, 9, {10}) * -0.5f;
                }
                if (x_36B4 == 0.0f) {
                    self->field_20 = 0;
                    self->field_24 = bitsOf(0.0f);
                    self->field_58 = 0;
                    if (self->dragging == 0) {
                        value_20 = self->field_20;
                        value = value_20 - 1;
                        if (value_20 == 1) {
                            exe::GuiScroller_ScrollTowardStart(self, self->field_24);
                            return;
                        }
                        if (value == 1) {
                            exe::GuiScroller_ScrollTowardEnd(self, self->field_24);
                            return;
                        }
                        guiWidget_0 = self->guiWidget_0.get();
                        if (!guiWidget_0) return;
                        leave = true;
                    }
                    else {
                        leave2 = true;
                    }
                }
            } while (false);
            if (!leave2) {
                if (leave) break;
                const s32 value2 = 0.0f > x_36B4 ? 2 : 1;
                self->field_20 = value2;
                self->field_24 = bitsOf(std::fabs(x_36B4 * 0.025f));
                self->field_58 = 0;
                if (self->dragging == 0) {
                    value_20 = self->field_20;
                    value = value_20 - 1;
                    if (value_20 == 1) {
                        exe::GuiScroller_ScrollTowardStart(self, self->field_24);
                        return;
                    }
                    if (value == 1) {
                        exe::GuiScroller_ScrollTowardEnd(self, self->field_24);
                        return;
                    }
                    guiWidget_0 = self->guiWidget_0.get();
                    if (!guiWidget_0) return;
                    break;
                }
            }
        }
        else if (self->dragging == 0) {
            value_20 = self->field_20;
            value = value_20 - 1;
            if (value_20 == 1) {
                exe::GuiScroller_ScrollTowardStart(self, self->field_24);
                return;
            }
            if (value == 1) {
                exe::GuiScroller_ScrollTowardEnd(self, self->field_24);
                return;
            }
            guiWidget_0 = self->guiWidget_0.get();
            if (!guiWidget_0) return;
            break;
        }
        auto* orCreate = exe::GuiManager_GetOrCreate(0);
        const float x_38 = self->field_38;
        float x = self->field_54 + x_38 + orCreate->field_60 - self->field_50;
        if (x_38 > x) x = x_38;
        const float x_2C = self->field_2C;
        const float x2 = x_2C + x_38;
        if (x > x2) x = x2;
        const float x_C = self->field_C;
        if (x_C > 0.0f) self->field_1C = (x - x_38) / x_2C * -x_C;
        local.field_0 = self->field_34;
        local.field_4 = x;
        auto* guiWidget_28 = self->guiWidget_28.get();
        local.field_8 = self->field_3C;
        exe::GuiWidget_SetResolvedPosition(guiWidget_28, &local);
        value_20 = self->field_20;
        value = value_20 - 1;
        if (value_20 == 1) {
            exe::GuiScroller_ScrollTowardStart(self, self->field_24);
            return;
        }
        if (value == 1) {
            exe::GuiScroller_ScrollTowardEnd(self, self->field_24);
            return;
        }
        guiWidget_0 = self->guiWidget_0.get();
        if (!guiWidget_0) return;
    } while (false);
    local.field_10 = self->field_1C;
    local.field_0 = self->field_10 + 0.0f;
    local.field_4 = self->field_14 + local.field_10;
    local.field_8 = 0.0f + self->field_18;
    exe::GuiWidget_SetResolvedPosition(guiWidget_0, &local);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_GuiScroller_Update), "menu_gui_scroller_update", "GuiScroller_Update", GAME_MEMBER(GuiScroller_Update)},
};
extern "C" const x32::Fn k3a_00683820 = GAME_MEMBER(GuiScroller_Update); extern "C" void k3_00683820(x32::Cpu& c) { k3a_00683820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
