#pragma once
#include <bit>

namespace optics {
inline constexpr float mapHeight = 10000.0f, mapFar = 15000.0f, oceanExtent = 50000.0f;
inline constexpr float foliageNear = 0.01f, foliageFar = 700.0f;
inline constexpr float shadowSunDistance = 10000.0f, shadowMargin = 30.0f;
inline constexpr float fadeDistance = 200.0f;
inline constexpr float displayFar = 20000.0f, menuFar = 10000.0f;   // displayFar: also the depth scale of shaderfx/lights/draw_depth*.shfx (z / 20000); the game camera's far plane: [scale_fire] display_far
inline constexpr float initialFar = 50000.0f, initialNear = 1.0f, initialDraw = 30000.0f;
inline constexpr float initialAngle = 0.69813174f, oceanNear = 1.5f, sceneNear = 0.5f;
inline constexpr float cockpitDetailNear = 0.1f, cockpitDetailFar = 10.0f;
inline constexpr float binocularNear = 1.5f;
inline constexpr float menuFogStart = 300.0f, previewFogStart = 500.0f, menuFogEnd = 10000.0f;
inline constexpr float menuFogDensity = 1.0f, menuFogHeight = 20.0f;
inline constexpr float reflectionFogDensity = 0.5f;
inline constexpr float reflectionFogEnd = 2000.0f;
struct CameraLens {
    void* fog{};
    float angle = initialAngle, nearest = initialNear, farthest = initialFar;
    void* depth{};
};
// Reflection and scene cameras can share a fog object.
struct LensFog {
    float density = 0.4f, start = 200.0f, end = 7000.0f, height = 200.0f;
    float verticalDensity = 0.4f, bottom = -120.0f, top = 800.0f;
    float falloff = 0.97f, low = -200.0f, high = -140.0f, blend = 0.995f;
};
CameraLens& camera(const void* shell);
CameraLens& atAddress(unsigned address);
LensFog& fog(const void* shell);
unsigned fogAddress(const void* shell);
unsigned depthAddress(const void* shell);
void beginFog(void* shell);
void endFog(void* shell);
void setDepth(void* shell, void* depth);
}
