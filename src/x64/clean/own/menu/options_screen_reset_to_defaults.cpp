// by hand: fix_menu, 15.12.2026; the judge: proven
#include "options_screen_reset_to_defaults_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_options_screen_reset_to_defaults {
namespace {
// 5EFAB0
void OptionsScreen_ResetToDefaults(OptionsScreen* self) {
    s32 activeUserSlot{};
    if (!exe::XenonSystemManager_HasSelectedUser(g_F8ABE8)) {
        activeUserSlot = 0;
    }
    else {
        activeUserSlot = exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8);
    }
    auto* object = &self->field_10;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    s32 global_F88A38 = g_F88A38;
    if (global_F88A38 == 0) global_F88A38 = game::exe::var::data::data_E19654;
    void* p = &self->field_B0;
    s32 local{};
    local = 0;
    exe::function_BF9DAA(&local, p, s32(std::strlen(as<char>(pointer<void>(global_F88A38)))) + 1, global_F88A38, -1);
    auto* p2 = &self->field_48;
    *p2 = 0;
    self->field_4A = 0;
    self->field_4C = 0;
    exe::function_A4D43A(activeUserSlot, 0, p, 0, 0, p2, 4, object);
    self->field_264 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::optionsScreen::resetToDefaults), "menu_options_screen_reset_to_defaults", "OptionsScreen_ResetToDefaults", GAME_MEMBER(OptionsScreen_ResetToDefaults)},
};
extern "C" const x32::Fn k3a_005EFAB0 = GAME_MEMBER(OptionsScreen_ResetToDefaults); extern "C" void k3_005EFAB0(x32::Cpu& c) { k3a_005EFAB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
