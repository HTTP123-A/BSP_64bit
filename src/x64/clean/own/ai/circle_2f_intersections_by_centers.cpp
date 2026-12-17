// by hand: fix_ai, 15.12.2026; the judge: proven
#include "circle_2f_intersections_by_centers_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::ai_circle_2f_intersections_by_centers {
namespace {
// 4F4520
// where two circles cut each other: 2 or 1 points, 0 = too far apart, -1 = one inside the other, -2 = the same circle
s32 Circle2f_IntersectionsByCenters(Circle2f* center1, Object_2* center2, float radius1, float radius2, Object_3* out1, Object_4* out2) {
    const float centerX = center1->centre, centerY = center1->field_4;
    Vector2f between{center2->field_0 - centerX, center2->field_4 - centerY};
    const float squared = double(between.field_0) * between.field_0 + double(between.field_4) * between.field_4;
    const float distance = squared > 1e-10 ? std::sqrt(squared) : 0.0f;
    const double reach = double(radius1) + radius2;
    if (distance > reach) return 0;
    if (g_E0830C > distance && exe::Math_RelativeEqualFloat(radius1, radius2)) return -2;
    const float larger = radius1 > radius2 ? radius1 : radius2, smaller = radius2 > radius1 ? radius1 : radius2;
    if (double(larger) - smaller > distance) return -1;
    const double square1 = double(radius1) * radius1;
    const float toChord = (double(distance) * distance - double(radius2) * radius2 + square1) / (double(distance) + distance);
    const float halfSquared = square1 - double(toChord) * toChord;
    const float half = std::sqrt(halfSquared);
    const float share = toChord / distance;
    const float alongX = share * between.field_0, alongY = share * between.field_4;
    const float middleX = centerX + alongX, middleY = centerY + alongY;
    if (exe::Math_RelativeEqualFloat(distance, float(reach))) {
        out2->field_4 = middleY;
        out2->field_0 = middleX;
        out1->field_0 = middleX;
        out1->field_4 = out2->field_4;
        return 1;
    }
    const float reciprocal = exe::Vector2f_ReciprocalLength(&between);
    const float directionX = reciprocal * between.field_0, directionY = reciprocal * between.field_4;
    const float sideX = -directionY * half, sideY = half * directionX;
    out1->field_0 = middleX - sideX;
    out1->field_4 = middleY - sideY;
    out2->field_0 = middleX + sideX;
    out2->field_4 = middleY + sideY;
    return 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Circle2f_IntersectionsByCenters), "ai_circle_2f_intersections_by_centers", "Circle2f_IntersectionsByCenters", GAME_REGISTERS(Circle2f_IntersectionsByCenters)},
};
extern "C" const x32::Fn k3a_004F4520 = GAME_REGISTERS(Circle2f_IntersectionsByCenters); extern "C" void k3_004F4520(x32::Cpu& c) { k3a_004F4520(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
