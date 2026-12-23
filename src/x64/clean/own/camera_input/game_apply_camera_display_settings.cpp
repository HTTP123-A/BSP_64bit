// by hand: fix_scene, 15.12.2026; the judge: proven
#include "own/camera_input/lens.h"
#include "own/mission/view_kind.h"
#include "own/weapons/scale_fire.h"
#include "game_apply_camera_display_settings_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::camera_input_game_apply_camera_display_settings {
namespace {
// 4DCDF0
void Game_ApplyCameraDisplaySettings(Game* self) {
    if (!self->camera) return;
    exe::Camera_SetAspectRatio(self->camera, g_109CF04->aspect);
    exe::Camera_SetClearFlags(self->camera, 7);
    Pair size = g_screenSize;
    exe::Viewport_SetDimensions(exe::Camera_GetViewport(self->camera), &size);
    exe::Camera_SetFarPlane(self->camera, ::scale_fire::settings().displayFar);   // ours [scale_fire] display_far (game optics::displayFar 20 km); the depth texture of the shaders (draw_depth.shfx z / 20000) and the focus blur keep 20 km
    const float angle = optics::camera(self->camera.get()).angle;
    const float factor = exe::GlobalConfig_GetSingleton()->viewFactors[::view::kindOf(self)] * g_F889B4;
    exe::Game_SetViewFov(self, angle / factor, ::view::kindOf(self));
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::BSP_Game_ApplyCameraDisplaySettings), "camera_input_game_apply_camera_display_settings", "Game_ApplyCameraDisplaySettings", GAME_MEMBER(Game_ApplyCameraDisplaySettings)},
};
extern "C" const x32::Fn k3a_004DCDF0 = GAME_MEMBER(Game_ApplyCameraDisplaySettings); extern "C" void k3_004DCDF0(x32::Cpu& c) { k3a_004DCDF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
