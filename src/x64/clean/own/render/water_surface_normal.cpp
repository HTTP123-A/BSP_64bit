// by hand: fix_scene, 15.12.2026; the judge: proven
#include "water_surface_normal_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_water_surface_normal {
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
    {EXE_ROW(fn::render::water_surface_normal_0078d3d0), "render_water_surface_normal", "water_surface_normal", GAME_MEMBER(water_surface_normal)},
};
extern "C" const x32::Fn k3a_0078D3D0 = GAME_MEMBER(water_surface_normal); extern "C" void k3_0078D3D0(x32::Cpu& c) { k3a_0078D3D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
