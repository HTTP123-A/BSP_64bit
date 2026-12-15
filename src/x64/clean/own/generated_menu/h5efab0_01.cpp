// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5efab0_calls.h"

namespace game::h5efab0 {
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
    if (global_F88A38 == 0) global_F88A38 = 0xe19654;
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
    {0x5EFAB0, "auto_menu", "OptionsScreen_ResetToDefaults", GAME_MEMBER(OptionsScreen_ResetToDefaults)},
};
const bool installed = install(rows);
}  // namespace
}
