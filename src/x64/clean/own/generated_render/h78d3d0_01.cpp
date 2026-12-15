// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h78d3d0_calls.h"

namespace game::h78d3d0 {
namespace {
// 78D3D0
// from the heights one metre to each side
Vec3* water_surface_normal(GameWorld* self, Vec3* to, float x, float z) {
    Vec3 alongX{};
    alongX.x = 1.0f;
    double height = exe::GameWorld_SampleWaterHeight(self, x + 1.0f, z);
    alongX.y = float(height - exe::GameWorld_SampleWaterHeight(self, x - 1.0f, z));
    Vec3 alongZ{};
    height = exe::GameWorld_SampleWaterHeight(self, x, z + 1.0f);
    alongZ.y = float(height - exe::GameWorld_SampleWaterHeight(self, x, z - 1.0f));
    alongZ.z = 1.0f;
    Vec3 result{};
    Vec3 normal = *exe::Vector3f_Cross(&result, &alongZ, &alongX);
    const float length = exe::Vector3f_Length(&normal);
    const float factor = length > 0.0f ? 1.0f / length : 0.0f;
    to->x = normal.x * factor;
    to->y = normal.y * factor;
    to->z = normal.z * factor;
    return to;
}

x32::Rep rows[] = {
    {0x78D3D0, "auto_render", "water_surface_normal", GAME_MEMBER(water_surface_normal)},
};
const bool installed = install(rows);
}  // namespace
}
