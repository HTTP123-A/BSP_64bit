// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h4dcdf0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::camera::BSP_Game_ApplyCameraDisplaySettings), "auto_camera_and_input", "Game_ApplyCameraDisplaySettings", GAME_MEMBER(Game_ApplyCameraDisplaySettings)},
};
extern "C" const x32::Fn k3a_004DCDF0 = GAME_MEMBER(Game_ApplyCameraDisplaySettings); extern "C" void k3_004DCDF0(x32::Cpu& c) { k3a_004DCDF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
