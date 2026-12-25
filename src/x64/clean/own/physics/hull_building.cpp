// hull_building.cpp - two questions that are asked over and over while a hull without hollows is wrapped round the points of a model (the pieces of a ship's hull
// that the physics lets touch and float): which point lies furthest out, and which triangle lies on the other side of an edge.
#include "../shared/working_precision.h"
#include "../shared/vectors.h"
#include "../auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game {
namespace {
constexpr s32 kNoPoint = -1;
template <class Real> float heightAlong(const Vec3& point, const Vec3& way) {
    return static_cast<float>(Real{point.x} * way.x + Real{point.y} * way.y + Real{point.z} * way.z);
}
// 40EF40: the number of the point furthest out along the way, kNoPoint if none may be used. Of equal ones the first; a height that is not a number beats nobody, but nobody beats it if it is the first
template <class Real> s32 furthestPoint(const Vec3* points, const Vec3& way, s32 count, const s32* mayBeUsed) {
    s32 best = kNoPoint;
    float highest = 0.0f;
    for (s32 i = 0; i < count; ++i) {
        if (!mayBeUsed[i]) continue;                                       // left out: 40C790 has seen that it is furthest only by a hair's breadth
        const float height = heightAlong<Real>(points[i], way);
        if (best != kNoPoint && !(height > highest)) continue;
        best = i;
        highest = height;
    }
    return best;
}

struct HullTriangle {
    s32 corners[3];                                                        // numbers of points
    s32 neighbours[3];                                                     // numbers of triangles: neighbours[i] lies beyond the edge that does not touch corners[i]
};
// C36730: the place where the triangle keeps its neighbour beyond the edge from a to b, whichever way round the edge is named. The caller reads it or writes a new one
s32* neighbourBeyond(HullTriangle* triangle, s32 a, s32 b) {
    for (int i = 0; i < 3; ++i) {
        const s32 from = triangle->corners[i], to = triangle->corners[(i + 1) % 3];
        if ((from == a && to == b) || (from == b && to == a)) return &triangle->neighbours[(i + 2) % 3];
    }
    return &global<s32>(exe::var::data::data_E1750C);                      // no such edge: a word that belongs to no triangle, -1 at the start
}
}  // namespace

// the points in edx, the way in ebx; on the stack how many points there are and the list of what may be used (its first word is the address of the entries)
void enterFurthestPoint(Cpu& c) {
    enterPrivate(c, 2, [&] {
        const Vec3 *points = incoming<const Vec3*>(c.edx), *way = incoming<const Vec3*>(c.ebx);
        const s32 count = incomingArgument<s32>(c, 0);
        const s32* mayBeUsed = incomingArgument<const Ref<s32>*>(c, 1)->get();
        return WorkingPrecision{}.single ? furthestPoint<float>(points, *way, count, mayBeUsed) : furthestPoint<double>(points, *way, count, mayBeUsed);
    });
}

static x32::Rep rows[] = {
    {EXE_ROW(fn::render::DYN_ConvexHull_FilteredSupportVertex_0040EF40), "hull_building", "furthest_point", enterFurthestPoint},
    {EXE_ROW(fn::ships::DYN_ConvexHull_FindNeighborSlot_00C36730), "hull_building", "neighbour_beyond", GAME_STDCALL(neighbourBeyond)},
};
extern "C" const x32::Fn k3a_00C36730 = GAME_STDCALL(neighbourBeyond); extern "C" void k3_00C36730(x32::Cpu& c) { k3a_00C36730(c); }   // K3 direct target
static const bool installed = install(rows);
}  // namespace game
