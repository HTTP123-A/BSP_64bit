// by hand: fix_scene, 15.12.2026; the judge: proven
#include "own/camera_input/lens.h"
#include "hud_plane_effects_screen_enter_calls.h"

namespace game::effects_hud_plane_effects_screen_enter {
namespace {
// 608C30
constexpr s32 kIsKindOf = 23;                                              // virtual function

void HudPlaneEffectsScreen_Enter(HudPlaneEffectsScreen* self) {
    self->field_104 = 0;
    exe::PlaneHudScreen_UpdateViewFov(self);
    auto* unit = self->unit.get();
    const bool cockpit = unit && !callVirtual<bool>(unit, kIsKindOf, {16}) && !callVirtual<bool>(unit, kIsKindOf, {22}) && self->hasCockpit != 0;
    if (cockpit) exe::PlaneHudScreen_EnsureCockpitCamera(self);
    else exe::PlaneHudScreen_EnsureChaseCamera(self);
    exe::PlaneHudScreen_SelectCamera(self);
    self->field_7C = -1.0f;
    std::memset(self->field_1C, 0, sizeof(self->field_1C));
    self->field_5C = 0;
    if (const auto* object = g_E188A8->field_19FC.get()) {
        self->field_80 = optics::camera(object).angle;
        self->field_84 = optics::camera(object).angle;
    }
    exe::RenderService_GetTransition(g_F8D39C, &self->transitionBefore.x, &self->transitionBefore.y, &self->transitionBefore.z);
    const float z = exe::GameTuning_GetSingleton()->planeTransition.z;
    const float y = exe::GameTuning_GetSingleton()->planeTransition.y;
    const float x = exe::GameTuning_GetSingleton()->planeTransition.x;
    exe::RenderService_SetTransition(g_F8D39C, {x, y, z}, {});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::HudPlaneEffectsScreen_Enter), "effects_hud_plane_effects_screen_enter", "HudPlaneEffectsScreen_Enter", GAME_MEMBER(HudPlaneEffectsScreen_Enter)},
};
const bool installed = install(rows);
}  // namespace
}
