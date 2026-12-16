#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h4dcdf0_types.h"

namespace game::h4dcdf0 {
inline Pair& g_screenSize = global<Pair>(0xF88994);
inline float& g_F889B4 = global<float>(0xF889B4);
inline Ref<DisplaySettings>& g_109CF04 = global<Ref<DisplaySettings>>(0x109CF04);
namespace exe {
inline void Viewport_SetDimensions(Word self, Word a1) { callVia<u32>(k3_00B1F940, 0xB1F940, self, {a1}); }
inline void Camera_SetAspectRatio(Word self, float a1) { callVia<u32>(k3_00B6FBD0, 0xB6FBD0, self, {a1}); }
inline void Camera_SetFarPlane(Word self, float a1) { call(0xB6FC10, self, {a1}); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline void Camera_SetClearFlags(Word self, Word a1) { callVia<u32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline GlobalConfig* GlobalConfig_GetSingleton() { return call<GlobalConfig*>(0x432650, 0); }
inline void Game_SetViewFov(Word self, float angle, Word kind) { callVia<u32>(k3_004DC940, 0x4DC940, self, {angle, kind}); }
}
}
