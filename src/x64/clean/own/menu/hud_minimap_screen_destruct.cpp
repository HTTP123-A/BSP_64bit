// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hud_minimap_screen_destruct_calls.h"

namespace game::menu_hud_minimap_screen_destruct {
namespace {
// 5C0520
void HudMinimapScreen_Destruct(HudMinimapScreen* self) {
    auto* callbackOwner = &self->observer;
    self->widget1c = game::exe::var::rdata::rdata_CF1404;
    callbackOwner->field_0 = game::exe::var::rdata::rdata_CF13EC;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_1C);
    self->field_180.destroy();
    const s32 value_148 = self->field_148;
    if (value_148 != 0) exe::free(value_148);
    self->field_148 = 0;
    self->field_14C = 0;
    self->field_150 = 0;
    const s32 value_138 = self->field_138;
    if (value_138 != 0) exe::free(value_138);
    self->field_138 = 0;
    self->field_13C = 0;
    self->field_140 = 0;
    const s32 value_128 = self->field_128;
    if (value_128 != 0) exe::free(value_128);
    self->field_128 = 0;
    self->field_12C = 0;
    self->field_130 = 0;
    const s32 value_118 = self->field_118;
    if (value_118 != 0) exe::free(value_118);
    self->field_118 = 0;
    self->field_11C = 0;
    self->field_120 = 0;
    const s32 value_108 = self->field_108;
    if (value_108 != 0) exe::free(value_108);
    auto* object = &self->markers;
    self->field_108 = 0;
    self->field_10C = 0;
    self->field_110 = 0;
    auto* child_4 = object->field_4.get();
    u32 local[2]{};
    exe::function_5BFAC0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudMinimapScreen_Destruct), "menu_hud_minimap_screen_destruct", "HudMinimapScreen_Destruct", GAME_MEMBER(HudMinimapScreen_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
