#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "game_apply_camera_display_settings_types.h"

namespace game::camera_input_game_apply_camera_display_settings {
inline Pair& g_screenSize = global<Pair>(game::exe::var::menu::cam4ScreenH);
inline float& g_F889B4 = global<float>(game::exe::var::settings::debugCameraValue);
inline Ref<DisplaySettings>& g_109CF04 = owners::application<Ref<DisplaySettings>>();
namespace exe {
inline void Viewport_SetDimensions(Word self, Word a1) { callVia<u32>(k3_00B1F940, game::exe::fn::render::viewportSize, self, {a1}); }
inline void Camera_SetAspectRatio(Word self, float a1) { callVia<u32>(k3_00B6FBD0, game::exe::fn::camera::BSP_Camera_SetAspectRatio, self, {a1}); }
inline void Camera_SetFarPlane(Word self, float a1) { callVia<u32>(k3_00B6FC10, game::exe::fn::planes::BSP_Camera_SetFarPlane, self, {a1}); }
inline Viewport* Camera_GetViewport(Word self) { return callVia<Viewport*>(k3_00B6FDE0, game::exe::fn::render::viewport, self); }
inline void Camera_SetClearFlags(Word self, Word a1) { callVia<u32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline GlobalConfig* GlobalConfig_GetSingleton() { return callVia<GlobalConfig*>(k3_00432650, game::exe::fn::score::settings, 0); }
inline void Game_SetViewFov(Word self, float angle, Word kind) { callVia<u32>(k3_004DC940, game::exe::fn::session::setUnitView, self, {angle, kind}); }
}
}
