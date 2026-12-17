// by hand: fix_menu, 15.12.2026; the judge: proven
#include "control_binding_screen_open_virtual_keyboard_calls.h"

namespace game::menu_control_binding_screen_open_virtual_keyboard {
namespace {
// 553BF0
void ControlBindingScreen_OpenVirtualKeyboard(ControlBindingScreen* self) {
    s32 activeUserSlot{};
    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
        activeUserSlot = 0;
    }
    else {
        activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    }
    self->field_E6 = 0;
    auto* object = &self->field_44;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    void* p = &self->field_60;
    object->field_14 = 0;
    object->field_18 = 0;
    std::memset(p, 0, 128u);
    exe::function_A4D43A(activeUserSlot, 0, &self->field_E6, 0, 0, p, 48, object);
    self->field_E4 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::ControlBindingScreen_OpenVirtualKeyboard), "menu_control_binding_screen_open_virtual_keyboard", "ControlBindingScreen_OpenVirtualKeyboard", GAME_MEMBER(ControlBindingScreen_OpenVirtualKeyboard)},
};
const bool installed = install(rows);
}  // namespace
}
