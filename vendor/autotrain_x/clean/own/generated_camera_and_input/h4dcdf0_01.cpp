// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4dcdf0_calls.h"

namespace game::h4dcdf0 {
namespace {
// 4DCDF0
void Game_ApplyCameraDisplaySettings(Game* self) {
    if (!self->camera) return;
    exe::Camera_SetAspectRatio(self->camera, g_109CF04->aspect);
    exe::Camera_SetClearFlags(self->camera, 7);
    Pair size = g_screenSize;
    exe::Viewport_SetDimensions(exe::Camera_GetViewport(self->camera), &size);
    exe::Camera_SetFarPlane(self->camera, 20000.0f);
    const float angle = self->camera->viewAngle;
    const float factor = exe::GlobalConfig_GetSingleton()->viewFactors[self->viewKind] * g_F889B4;
    exe::Game_SetViewFov(self, angle / factor, self->viewKind);
}

x32::Rep rows[] = {
    {0x4DCDF0, "auto_camera_and_input", "Game_ApplyCameraDisplaySettings", GAME_MEMBER(Game_ApplyCameraDisplaySettings)},
};
const bool installed = install(rows);
}  // namespace
}
