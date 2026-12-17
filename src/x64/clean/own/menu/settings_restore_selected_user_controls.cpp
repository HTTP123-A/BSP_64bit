// by hand: fix_menu, 15.12.2026; the judge: proven
#include "settings_restore_selected_user_controls_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_settings_restore_selected_user_controls {
namespace {
// 8D45D0
void Settings_RestoreSelectedUserControls(Settings* self) {
    Object_2 local{};
    local.field_4 = 268697621;
    local.field_8 = 268697636;
    local.field_C = 268697602;
    local.field_10 = 268697603;
    local.field_0 = 0;
    exe::XUserReadProfileSettings(0, 0, 4, &local.field_4, &local, 0, 0);
    auto* new_ = exe::operator_new(local.field_0);
    if (exe::XUserReadProfileSettings(0, exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 4, &local.field_4, &local, new_, 0) != 0) {
        return;
    }
    s32 value_20 = new_->field_4->field_20;
    if (value_20 != 2) value_20 = value_20 != 1;
    g_E188A8->field_6AC = value_20;
    self->swapsSticks = new_->field_4->field_48 == 0;
    const bool yes = new_->field_4->field_70 != 0;
    self->invertsPlane = yes;
    self->invertsCamera = yes;
    self->hasNoRumble = new_->field_4->field_98 == 0;
    exe::free(new_);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Settings_RestoreSelectedUserControls), "menu_settings_restore_selected_user_controls", "Settings_RestoreSelectedUserControls", GAME_MEMBER(Settings_RestoreSelectedUserControls)},
};
extern "C" const x32::Fn k3a_008D45D0 = GAME_MEMBER(Settings_RestoreSelectedUserControls); extern "C" void k3_008D45D0(x32::Cpu& c) { k3a_008D45D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
