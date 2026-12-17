#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_plane_effects_screen_enter_types.h"

namespace game::effects_hud_plane_effects_screen_enter {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline void RenderService_GetTransition(Word self, Word a1, Word a2, Word a3) { callVia<u32>(k3_00B0CFC0, game::exe::fn::render::BSP_RenderService_GetTransition, self, {a1, a2, a3}); }
inline void RenderService_SetTransition(Word self, const Vec3& a, const Vec3& b) { callVia<u32>(k3_00B0D6A0, game::exe::fn::render::BSP_RenderService_SetTransition, self, {a.x, a.y, a.z, b.x, b.y, b.z}); }
inline GameTuning* GameTuning_GetSingleton() { return callVia<GameTuning*>(k3_0042E740, game::exe::fn::settings::tuning, 0); }
inline void PlaneHudScreen_EnsureChaseCamera(Word self) { callVia<u32>(k3_00605E50, game::exe::fn::planes::BSP_PlaneHudScreen_EnsureChaseCamera, self); }
inline void PlaneHudScreen_UpdateViewFov(Word self) { callVia<u32>(k3_006068A0, game::exe::fn::planes::BSP_PlaneHudScreen_UpdateViewFov, self); }
inline void PlaneHudScreen_EnsureCockpitCamera(Word self) { callVia<u32>(k3_00607F60, game::exe::fn::planes::BSP_PlaneHudScreen_EnsureCockpitCamera, self); }
inline void PlaneHudScreen_SelectCamera(Word self) { callVia<u32>(k3_00608B60, game::exe::fn::planes::BSP_PlaneHudScreen_SelectCamera, self); }
}
}
