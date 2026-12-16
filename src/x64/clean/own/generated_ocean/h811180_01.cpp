// by hand: fix_scene, 15.12.2026; the judge: proven
#include "h811180_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h811180 {
namespace {
// 811180
Vec3 minus(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
float square(const Vec3& v) { return v.y * v.y + v.x * v.x + v.z * v.z; }
// 0 = the newest
const WakePoint& wakePoint(const Unit* self, s32 age) { return self->wake[(self->wakeCurrent - age + kWakePoints) % kWakePoints]; }

// where a point lies beside the wake: across (left negative, right positive) and along, counted from the newest point
void Unit_DecomposeAgainstWake(const Unit* self, const Vec3* point, float* across, float* along) {
    const Vec3 place = *point;
    float least = 3.4028235e+38f;
    s32 nearest = -1;
    for (s32 i = 0; i < kWakePoints; ++i) {
        const float distance = square(minus(place, wakePoint(self, i).position));
        if (least > distance) {
            least = distance;
            nearest = i;
        }
    }
    s32 newer = nearest;                                                  // the piece of the wake from newer to newer + 1
    if (nearest == kWakePoints - 1) newer = nearest - 1;
    else if (nearest != 0) {
        const Vec3 toOlder = minus(place, wakePoint(self, nearest + 1).position);
        const Vec3 toNewer = minus(place, wakePoint(self, nearest - 1).position);
        if (!(square(toNewer) > square(toOlder))) newer = nearest - 1;
    }
    Vec3 direction = minus(wakePoint(self, newer).position, wakePoint(self, newer + 1).position);
    exe::Geometry_NormalizeVectorWithFloor(&direction);
    const Vec3 way = minus(wakePoint(self, newer).position, place);
    const float ahead = way.z * direction.z + way.x * direction.x + way.y * direction.y;
    float length = ahead;
    for (s32 i = 0; i <= newer; ++i) length += wakePoint(self, i).length;
    const float turn = direction.z * way.x - way.z * direction.x;
    const float side = turn < 0.0f ? -1.0f : turn > 0.0f ? 1.0f : 0.0f;
    const Vec3 beside = minus(way, {direction.x * ahead, direction.y * ahead, direction.z * ahead});
    const float distance = square(beside);
    *across = side * (distance > 1e-10 ? std::sqrt(distance) : 0.0f);
    *along = length;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_Unit_DecomposeAgainstWake), "auto_ocean", "Unit_DecomposeAgainstWake", GAME_MEMBER(Unit_DecomposeAgainstWake)},
};
extern "C" const x32::Fn k3a_00811180 = GAME_MEMBER(Unit_DecomposeAgainstWake); extern "C" void k3_00811180(x32::Cpu& c) { k3a_00811180(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
