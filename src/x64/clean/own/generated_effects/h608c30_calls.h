#pragma once
#include "h608c30_types.h"

namespace game::h608c30 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline void RenderService_GetTransition(Word self, Word a1, Word a2, Word a3) { call(0xB0CFC0, self, {a1, a2, a3}); }
inline void RenderService_SetTransition(Word self, const Vec3& a, const Vec3& b) { call(0xB0D6A0, self, {a.x, a.y, a.z, b.x, b.y, b.z}); }
inline GameTuning* GameTuning_GetSingleton() { return call<GameTuning*>(0x42E740, 0); }
inline void PlaneHudScreen_EnsureChaseCamera(Word self) { call(0x605E50, self); }
inline void PlaneHudScreen_UpdateViewFov(Word self) { call(0x6068A0, self); }
inline void PlaneHudScreen_EnsureCockpitCamera(Word self) { call(0x607F60, self); }
inline void PlaneHudScreen_SelectCamera(Word self) { call(0x608B60, self); }
}
}
