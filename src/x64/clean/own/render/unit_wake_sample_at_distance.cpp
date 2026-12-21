// by hand: fix_scene, 15.12.2026; the judge: proven
#include "own/ships/wake.h"
#include "unit_wake_sample_at_distance_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_unit_wake_sample_at_distance {
namespace {
// 810630
constexpr double kQuarterTurn = 1.5707963705062866;
constexpr double kFullTurn = 6.2831854820251465;

// heading to direction
void setDirection(Vec3& to, double heading) {
    float angle = float(kQuarterTurn - heading);
    if (angle < 0.0f) angle = float(angle + kFullTurn);
    to.x = float(std::cos(double(angle)));
    to.y = 0.0f;
    to.z = float(std::sin(double(angle)));
}

void UnitWake_SampleAtDistance(UnitWake* self, float distance, Vec3* position, Vec3* direction, float* strength) {
    const auto& wake = ::ships::wakeAt(self);
    if (distance <= 0.0f) {                                               // ahead of the newest point
        const auto& newest = wake.points[wake.current];
        setDirection(*direction, newest.heading);
        Vec3 way{direction->x * distance, 0.0f * distance, direction->z * distance};
        position->x = newest.x - way.x;
        position->y = newest.y - way.y;
        position->z = newest.z - way.z;
        return;
    }
    s32 index = wake.current;
    float angleBefore = wake.points[index].heading;
    float angle = angleBefore;
    s32 steps = 0;
    for (; steps < kWakePoints; ++steps) {
        angle = wake.points[index].heading;
        const float length = wake.points[index].distance;
        if (!(distance > length)) {
            distance /= length;
            break;
        }
        distance -= length;
        index = index > 0 ? index - 1 : kWakePoints - 1;
        angleBefore = angle;
    }
    if (steps == kWakePoints) distance = 1.0f;
    const auto& next = wake.points[index != kWakePoints - 1 ? index + 1 : 0];
    const auto& point = wake.points[index];
    const double exactRest = 1.0 - distance;
    const float rest = float(exactRest);
    const Vec3 a{next.x * rest, next.y * rest, next.z * rest};
    const Vec3 b{point.x * distance, point.y * distance, point.z * distance};
    position->x = b.x + a.x;
    position->y = b.y + a.y;
    position->z = b.z + a.z;
    const float turn = exe::Math_SubtractWrappedAngle(angleBefore, angle);
    setDirection(*direction, exe::Math_AddWrappedAngle(angle, float(turn * exactRest)));
    *strength = float(double(point.turn) * distance + next.turn * exactRest);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::pointOnWake), "render_unit_wake_sample_at_distance", "UnitWake_SampleAtDistance", GAME_MEMBER(UnitWake_SampleAtDistance)},
};
extern "C" const x32::Fn k3a_00810630 = GAME_MEMBER(UnitWake_SampleAtDistance); extern "C" void k3_00810630(x32::Cpu& c) { k3a_00810630(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
