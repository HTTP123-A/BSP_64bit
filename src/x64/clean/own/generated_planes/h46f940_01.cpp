// by hand: fix_rest, 15.12.2026; the judge: weak
#include "h46f940_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h46f940 {
namespace {
// 46F940
// the points of two lines (a place and a direction each) that are nearest to each other, and their distance. A dot product of exactly 1 counts as parallel
float Geometry_ClosestPointsBetweenLines(Vec3* start, Vec3* along, Vec3* otherStart, float otherX, float otherY, float otherZ, Vec3* onLine, Vec3* onOther) {
    const Exact a = exact(*along), b = {otherX, otherY, otherZ};
    Vec3 here{}, there{};
    float distance = 0.0f;
    if (float(dot(a, b)) == 1.0f) {
        here = *start;
        Vec3 point{}, direction{otherX, otherY, otherZ};
        there = *exe::Geometry_ClosestPointOnLine(&point, &here, otherStart, &direction, &distance);
    }
    else {
        const Vec3 from = *start, otherFrom = *otherStart;
        const Exact between = exact(from - otherFrom);
        const double aa = float(dot(a, a)), ab = float(dot(a, b)), bb = float(dot(b, b));
        const double ad = float(dot(a, between)), bd = float(dot(b, between));
        const double t = float((bd * aa - ad * ab) / (bb * aa - ab * ab));
        const double s = float(-((ad - t * ab) / aa));
        here = from + rounded(a * s);
        there = otherFrom + rounded(b * t);
        Vec3 gap = here - there;
        distance = exe::Vector3_LengthFloatThreshold(&gap);
    }
    if (onLine) *onLine = here;
    if (onOther) *onOther = there;
    return distance;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Geometry_ClosestPointsBetweenLines), "auto_planes", "Geometry_ClosestPointsBetweenLines", GAME_REGISTERS(Geometry_ClosestPointsBetweenLines)},
};
extern "C" const x32::Fn k3a_0046F940 = GAME_REGISTERS(Geometry_ClosestPointsBetweenLines); extern "C" void k3_0046F940(x32::Cpu& c) { k3a_0046F940(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
