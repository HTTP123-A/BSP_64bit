// by hand: fix_rest, 15.12.2026; the judge: proven
#include "dyn_convex_hull_generate_triangles_calls.h"

namespace game::ships_dyn_convex_hull_generate_triangles {
namespace {
// C5DAE0
template <class T> Ref<T> newArray(u32 words) {                           // words of 4 bytes; a number that is too large asks for everything, and gets nothing
    const u64 bytes = u64(words) * 4;
    return {u32(exe::operator_new(bytes >> 32 != 0 ? 0xFFFFFFFF : u32(bytes)))};
}
template <class T> void freeArray(Ref<T> array) { if (array) exe::free(array); }

// the convex hull of the points as triangles. 0: good, 1: not possible
s32 DYN_ConvexHull_GenerateTriangles(HullResult* result, const HullDescription* wanted) {
    s32 answer = 1;
    const Ref<Vec3> points = newArray<Vec3>(std::max(wanted->pointCount, 8u) * 3);
    u32 pointCount{};
    Vec3 scale{};
    if (wanted->pointCount != 0 && exe::DYN_ConvexHull_CleanupPoints(points, wanted->pointCount, wanted->points, wanted->stride, &pointCount, wanted->normalEpsilon, &scale)) {
        for (u32 i = 0; i < pointCount; ++i) {
            Vec3& point = points.get()[i];
            point = {point.x * scale.x, point.y * scale.y, point.z * scale.z};
        }
        Ref<u32> triangles{};
        u32 faces{};
        if (exe::DYN_ConvexHull_CollectTriangles(pointCount, points, &triangles, &faces, wanted->maxVertices) != 0) {
            const u32 indices = faces * 3;
            const Ref<Vec3> used = newArray<Vec3>(pointCount * 3);
            exe::DYN_ConvexHull_CompactVertices(pointCount, &pointCount, points, used, triangles, indices);
            answer = 0;
            const bool polygons = !(wanted->flags & 1), reversed = wanted->flags & 2;
            result->pointCount = pointCount;
            result->arePolygons = polygons;
            result->points = newArray<Vec3>(pointCount * 3);
            result->faceCount = faces;
            result->indexCount = polygons ? indices + faces : indices;
            result->indices = newArray<u32>(result->indexCount);
            std::memcpy(result->points.get(), used.get(), pointCount * 12);
            u32* to = result->indices.get();
            const u32* corner = triangles.get();
            for (u32 i = 0; i < faces; ++i, corner += 3) {
                if (polygons) *to++ = 3;
                *to++ = corner[reversed ? 2 : 0];
                *to++ = corner[1];
                *to++ = corner[reversed ? 0 : 2];
            }
            freeArray(triangles);
            freeArray(used);
        }
    }
    freeArray(points);
    return answer;
}

// ---- functions whose arguments come in registers
void enter_C5DAE0(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_ConvexHull_GenerateTriangles(incoming<HullResult*>(c.eax), incomingArgument<HullDescription*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::ships::DYN_ConvexHull_GenerateTriangles_00C5DAE0), "ships_dyn_convex_hull_generate_triangles", "DYN_ConvexHull_GenerateTriangles", enter_C5DAE0},
};
const bool installed = install(rows);
}  // namespace
}
