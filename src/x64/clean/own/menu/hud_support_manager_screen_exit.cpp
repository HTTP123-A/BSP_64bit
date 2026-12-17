// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_support_manager_screen_exit_calls.h"

namespace game::menu_hud_support_manager_screen_exit {
namespace {
// 662470
s32 HudSupportManagerScreen_Exit(HudSupportManagerScreen* self) {
    self->field_74 = 0.0f;
    callVirtual(g_E198C4->field_C4->field_64.get(), 13, {0});
    exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
    if (self->field_2C1 != 0) {
        auto* highlight = as<Object_6>(self->highlight[27].get());
        if (highlight) callVirtual(highlight, 1, {1});
        self->field_2C1 = 0;
        callVirtual(self->highlight[7].get(), 13, {1});
        callVirtual(self->highlight[8].get(), 13, {1});
    }
    if (self->field_2C0 != 0) {
        auto* highlight2 = as<Object_7>(self->highlight[24].get());
        if (highlight2) callVirtual(highlight2, 1, {1});
        self->field_2C0 = 0;
        callVirtual(self->highlight[9].get(), 13, {1});
        callVirtual(self->highlight[10].get(), 13, {1});
    }
    if (self->field_2DC != 0) {
        self->field_2E0 = 0.0f;
        exe::HudSupportManagerScreen_LayoutScrollRows(self);
    }
    self->field_2E0 = 0.0f;
    exe::HudSupportManagerScreen_LayoutScrollRows(self);
    callVirtual(self->highlight[self->field_324].get(), 13, {0});
    auto* child_2E8 = self->field_2E8.get();
    auto* child_0 = child_2E8->field_0.get();
    child_2E8->field_0.address = addressOf(child_2E8);
    auto* child_2E82 = self->field_2E8.get();
    child_2E82->field_4.address = addressOf(child_2E82);
    self->field_2EC = 0;
    if (child_0 != self->field_2E8.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_2E8.get()) break;
            child_0 = child_02;
        }
    }
    exe::HudSupportManager_ClearLoadoutIcons(self);
    callVirtual(self->highlight[44].get(), 22, {&self->field_194});
    callVirtual(self->highlight[45].get(), 13, {1});
    callVirtual(self->highlight[37].get(), 13, {0});
    auto* object = &self->field_CC;
    s32 value = 4;
    s32 value2{};
    for (;;) {
        callVirtual(object->field_0.get(), 13, {0});
        object = advance(object, 4);
        value2 = value - 1;
        if (value == 1) break;
        value = value2;
    }
    callVirtual(self->field_1B0.get(), 13, {value2});
    callVirtual(self->field_78.get(), 13, {value2});
    if (g_E188D8 != 0) {
        auto* object_9 = g_E188A8.get();
        const s32 value3 = pointer<u8>(at<s32>(object_9, object_9->field_18EC * 4 + 6348))[25];
        if (value3 == 0 && object_9->field_19C4 == 0) exe::HudPanel_SetVisible3(g_E198C4->hudPanel_58, 1);
    }
    exe::InGameInterface_CollapseOverlays(g_E198C4, 0, 0);
    exe::SupportManager_PlayCloseSound(self);
    exe::HudCounters_RestoreHiddenA5(g_E198C4->hudCounters_C8);
    return exe::HudCounters_Relayout(g_E198C4->hudCounters_C8);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudSupportManagerScreen_Exit), "menu_hud_support_manager_screen_exit", "HudSupportManagerScreen_Exit", GAME_MEMBER(HudSupportManagerScreen_Exit)},
};
const bool installed = install(rows);
}  // namespace
}
