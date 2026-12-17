// by hand: fix_menu, 15.12.2026; the judge: proven
#include "options_screen_reset_language_state_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_options_screen_reset_language_state {
namespace {
// 5EF550
// to polish: 2 places without a name
void OptionsScreen_ResetLanguageState(OptionsScreen* self) {
    auto* object = &self->field_2C;
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    std::memset(pointer<void>(self->field_26C), 0, u32(self->field_70));
    auto* object2 = &self->field_48;
    Object_4 local{};
    local.field_2.address = addressOf(object2);
    auto* object3 = advance(object2, 2);
    Object_3* object4{};
    for (;;) {
        object4 = advance(object2, 2);
        if (object2->field_0 == 0) break;
        object2 = object4;
    }
    local.field_0 = u16(u16(s32(addressOf(object4) - addressOf(object3)) >> 1) + 1);
    object->field_0 = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    object->field_10 = 0;
    object->field_14 = 0;
    object->field_18 = 0;
    exe::function_A4D464(0, game::exe::var::text::en_US, 1, &local, self->field_70, self->field_26C, object);
    self->field_265 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_OptionsScreen_ResetLanguageState), "menu_options_screen_reset_language_state", "OptionsScreen_ResetLanguageState", GAME_MEMBER(OptionsScreen_ResetLanguageState)},
};
extern "C" const x32::Fn k3a_005EF550 = GAME_MEMBER(OptionsScreen_ResetLanguageState); extern "C" void k3_005EF550(x32::Cpu& c) { k3a_005EF550(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
