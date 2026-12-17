// by hand: fix_ai, 15.12.2026; the judge: proven
#include "hud_support_manager_screen_world_to_map_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_hud_support_manager_screen_world_to_map {
namespace {
// 658580
Object_2* HudSupportManagerScreen_WorldToMap(HudSupportManagerScreen* self, Object_2* object, float x2, u32, float x4) {
    const auto* size = exe::GuiWidget_GetSize(g_E198C4->field_BC->guiWidget_1C0);
    const float width = size->field_0;
    const float height = size->field_4;
    const float left = self->field_460;
    const float across = float((double(x2) - left) / (double(self->field_46C) - left));
    object->field_0 = float(double(width) * across + 0.0);
    const float top = self->field_468;
    const float down = float((double(x4) - top) / (double(self->field_474) - top));
    object->field_4 = float(double(height) * down + 0.0);
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_WorldToMap), "menu_hud_support_manager_screen_world_to_map", "HudSupportManagerScreen_WorldToMap", GAME_MEMBER(HudSupportManagerScreen_WorldToMap)},
};
extern "C" const x32::Fn k3a_00658580 = GAME_MEMBER(HudSupportManagerScreen_WorldToMap); extern "C" void k3_00658580(x32::Cpu& c) { k3a_00658580(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
