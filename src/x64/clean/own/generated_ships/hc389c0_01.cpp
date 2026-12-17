// by hand: fix_rest, 15.12.2026; the judge: proven
#include "hc389c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hc389c0 {
namespace {
// C389C0
Edge edgeBetween(u16 a, u16 b) {
    if (a < b) return {a, b, {}, 0};
    return {b, a, {}, 0};
}

void setVertices(ConvexHull* self, s32 count, const Vec3* points) {
    auto& vertices = self->vertices;
    if (u32(count) > vertices.count && u32(count) > vertices.capacity) {
        vertices.capacity = count;
        const Ref<HullVertex> larger{u32(exe::operator_new(count * 16))};
        for (u32 i = 0; i < vertices.count; ++i) larger.get()[i] = vertices.items.get()[i];
        if (vertices.items) exe::free(vertices.items);
        vertices.items = larger;
    }
    vertices.count = count;
    Vec3& low = self->lowest;
    Vec3& high = self->highest;
    low = {3.4028235e+38f, 3.4028235e+38f, 3.4028235e+38f};
    high = {-3.4028235e+38f, -3.4028235e+38f, -3.4028235e+38f};
    for (s32 i = 0; i < count; ++i) {
        const Vec3 point = points[i];
        vertices.items.get()[i].place = point;
        if (low.x > point.x) low.x = point.x;
        if (low.y > point.y) low.y = point.y;
        if (low.z > point.z) low.z = point.z;
        if (point.x > high.x) high.x = point.x;
        if (point.y > high.y) high.y = point.y;
        if (point.z > high.z) high.z = point.z;
    }
}

void resizeNeighbours(Array<u16>& list, u32 count) {
    if (count > list.count) {
        if (count > list.capacity) {
            list.capacity = count;
            const Ref<u16> larger{u32(exe::operator_new(count * 2))};
            for (u32 i = 0; i < list.count; ++i) larger.get()[i] = list.items.get()[i];
            if (list.items) exe::free(list.items);
            list.items = larger;
        }
        for (u32 i = list.count; i < count; ++i) list.items.get()[i] = 0;
    }
    list.count = count;
}

// takes the points and the triangles of a hull, and finds the neighbours of every vertex
void DYN_ConvexHull_BuildVertexAdjacency(ConvexHull* self, s32 count, const Vec3* points, s32 faceCount, const s32 (*faces)[3]) {
    setVertices(self, count, points);

    Array<Array<u16>> neighbours{};                                       // one list for every vertex
    if (count != 0) {
        neighbours.capacity = count;
        neighbours.items.address = exe::operator_new(count * 12);
        for (u32 i = 0; i < u32(count); ++i) neighbours.items.get()[i] = {};
    }
    neighbours.count = count;
    EdgeMap edges{};
    const Ref<u16> notUsed{u32(exe::operator_new(faceCount * 2))};
    for (u32 i = 0; i < u32(faceCount); ++i) notUsed.get()[i] = 0;

    for (s32 face = 0; face < faceCount; ++face) {
        const s32 a = faces[face][0], b = faces[face][1], c = faces[face][2];
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, a, b);
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, b, a);
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, a, c);
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, c, a);
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, b, c);
        exe::DYN_ConvexHull_AppendUniqueNeighbor(&neighbours, c, b);
        FoundAndEdges now{{}, {edgeBetween(u16(a), u16(b)), edgeBetween(u16(a), u16(c)), edgeBetween(u16(b), u16(c))}};
        for (Edge& edge : now.edges) {
            exe::DYN_EdgeHashMap_Find(&edge, &now.found, &edges);
            Edge* known = now.found.get();
            Edge* to = known ? known : &edge;
            to->faces[to->faceCount] = u16(face);                         // a closed hull has two faces at every edge
            ++to->faceCount;
            if (!known) exe::DYN_EdgeHashMap_FindOrInsert(&edge, &edges);
        }
    }

    resizeNeighbours(self->neighbours, count + faceCount * 3);
    s32 next = 0;
    for (s32 i = 0; i < count; ++i) {
        const Array<u16>& list = neighbours.items.get()[i];
        u16* to = self->neighbours.items.get();
        self->vertices.items.get()[i].neighbours = u16(next);
        to[next++] = u16(list.count);
        for (s32 k = 0; k < s32(list.count); ++k) to[next++] = list.items.get()[k];
    }

    for (s32 x = -1; x <= 1; ++x) {
        for (s32 y = -1; y <= 1; ++y) {
            for (s32 z = -1; z <= 1; ++z) {
                if (x == 0 && y == 0 && z == 0) continue;
                const Vec3 direction{float(x), float(y), float(z)};
                self->support[x + 1][y + 1][z + 1] = u16(exe::DYN_ConvexHull_SupportVertex(&direction, self));
            }
        }
    }

    if (notUsed) exe::free(notUsed);
    exe::DYN_EdgeHashMap_Clear(&edges);
    if (neighbours.items) {
        for (u32 i = 0; i < u32(count); ++i) {
            const Ref<u16> list = neighbours.items.get()[i].items;
            if (list) exe::free(list);
        }
        exe::free(neighbours.items);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::DYN_ConvexHull_BuildVertexAdjacency_00C389C0), "auto_ships", "DYN_ConvexHull_BuildVertexAdjacency", GAME_MEMBER(DYN_ConvexHull_BuildVertexAdjacency)},
};
extern "C" const x32::Fn k3a_00C389C0 = GAME_MEMBER(DYN_ConvexHull_BuildVertexAdjacency); extern "C" void k3_00C389C0(x32::Cpu& c) { k3a_00C389C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
