// convex_hull_build_vertex_adjacency.cpp - a convex hull of the ship collision model takes its vertices and triangles: the points, their
// bounding box, for every vertex the list of its neighbours (laid out flat), and for 26 directions the vertex that lies farthest.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/x87_copy.h"
#include "own/auto/auto_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include <cstring>

namespace ships_convex_hull_build_vertex_adjacency {
namespace {
using namespace ::game;

namespace exe = ::game::exe;

template <class T> struct Array { Ref<T> items; u32 count, capacity; };
struct Vertex { float place[3]; u16 firstNeighbour; u16 unused; };         // firstNeighbour: where its list starts in the flat table
static_assert(sizeof(Vertex) == 16 && offsetof(Vertex, firstNeighbour) == 12);
struct ConvexHull {
    Array<Vertex> vertices;
    Array<u16> neighbours;                                                 // for every vertex: how many, then their numbers
    float lowest[3], highest[3];
    u16 farthest[3][3][3];                                                 // the farthest vertex in the directions -1, 0, 1 of x, y, z
};
static_assert(offsetof(ConvexHull, neighbours) == 0xC && offsetof(ConvexHull, lowest) == 0x18 && offsetof(ConvexHull, highest) == 0x24);
static_assert(offsetof(ConvexHull, farthest) == 0x30);

struct Edge { u16 low, high; u16 faces[2]; u32 faceCount; };               // the faces that share an edge, by the numbers of its ends
static_assert(sizeof(Edge) == 12 && offsetof(Edge, faces) == 4 && offsetof(Edge, faceCount) == 8);
struct EdgeMap { u32 buckets[128]; u32 count; };
static_assert(sizeof(EdgeMap) == 0x204);
struct Triangle { u32 corner[3]; };

// the exe's frame: three words of the exception record, 0x254 bytes of locals and the four saved registers; the places of the
// locals that the callees are handed (relative to the return address)
constexpr u32 kFrameBytes = 624;
constexpr s32 kNeighbourLists = -596;                                      // Array<Array<u16>>: the neighbours found so far, for each vertex
constexpr s32 kScratch = -584;                                             // the table of one word per triangle, later the direction asked for
constexpr s32 kFoundEdge = -568;                                           // where the edge map answers
constexpr s32 kEdges = -564;                                               // the three edges of the triangle
constexpr s32 kEdgeMap = -528;
constexpr s32 kMapBytes = 512;                                             // the buckets; the count behind them is set apart
constexpr u32 kEdgesPerTriangle = 3, kNeighboursPerTriangle = 3, kListBytes = 12;
constexpr s32 kAround = 1;                                                 // directions are -1, 0 and 1 on each axis

struct Scratch { Ref<u16> items; u32 count, capacity; Ref<u16> block; };
static_assert(sizeof(Scratch) == 16);

u32 newBlock(u32 bytes) { return call(exe::fn::memory::takeBytes, 0, {bytes}); }
u32 freeBlock(u32 block) { return call(exe::fn::crt::free, 0, {block}); }

// the block of an array of the game is replaced by a bigger one: the first `count` items are copied, the old block goes
template <class T> void growArray(Array<T>& array, u32 capacity) {
    array.capacity = capacity;
    T* block = reinterpret_cast<T*>(static_cast<uintptr_t>(newBlock(capacity * sizeof(T))));
    T* to = block;
    for (u32 i = 0; i < array.count; ++i, ++to) {
        if (to) *to = array.items.get()[i];
    }
    if (array.items) freeBlock(array.items.address);
    array.items.address = addressOf(block);
}

// DYN_ConvexHull_AppendUniqueNeighbor: the list of `vertex` gets `neighbour`, when it has not got it yet
void addNeighbour(u32 lists, u32 vertex, u32 neighbour) {
    callWith<s32>(exe::fn::ships::DYN_ConvexHull_AppendUniqueNeighbor_00C35DE0, {{&Cpu::ecx, lists}, {&Cpu::eax, vertex}, {&Cpu::ebx, neighbour}}, {});
}

// the edge of the triangle between two corners: the smaller number first
void setEdge(Edge& edge, u32 one, u32 other) {
    const bool inOrder = static_cast<u16>(one) < static_cast<u16>(other);
    edge.low = static_cast<u16>(inOrder ? one : other);
    edge.high = static_cast<u16>(inOrder ? other : one);
    edge.faceCount = 0;
}

// a face is put behind the others the edge has (the faces are two words after the ends; the count is not limited)
void addFace(Edge& edge, u16 face) {
    reinterpret_cast<u16*>(reinterpret_cast<u8*>(&edge) + offsetof(Edge, faces))[edge.faceCount] = face;
    edge.faceCount += 1;
}

// C389C0
// `count` points (3 floats) and `triangleCount` triangles (3 corner numbers) become the hull's tables. The answer is the eax the exe has at its end.
u32 buildVertexAdjacency(ConvexHull* hull, u32 count, const float* points, s32 triangleCount, const Triangle* triangles) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kFrameBytes);
    auto& lists = frameWord<Array<Array<u16>>>(entry, kNeighbourLists);
    auto& scratch = frameWord<Scratch>(entry, kScratch);
    auto& found = frameWord<Ref<Edge>>(entry, kFoundEdge);
    auto* edges = x32::gp<Edge>(entry + kEdges);
    const u32 map = entry + kEdgeMap;

    // the vertices
    if (count > hull->vertices.count && count > hull->vertices.capacity) growArray(hull->vertices, count);
    hull->vertices.count = count;
    for (float& value : hull->lowest) std::memcpy(&value, x32::gp<u32>(exe::var::rdata::rdata_D7A248), sizeof(float));
    for (float& value : hull->highest) std::memcpy(&value, x32::gp<u32>(exe::var::rdata::rdata_D7A244), sizeof(float));
    for (u32 i = 0; static_cast<s32>(count) > 0 && i < count; ++i) {
        Vertex& vertex = hull->vertices.items.get()[i];
        std::memcpy(vertex.place, points + 3 * i, sizeof(vertex.place));
        for (int axis = 0; axis < 3; ++axis) {
            const float value = x87Copy(points[3 * i + axis]);
            if (hull->lowest[axis] > value) hull->lowest[axis] = value;
            if (value > hull->highest[axis]) hull->highest[axis] = value;
        }
    }

    // a list for every vertex
    lists = {};
    if (count != 0) {
        lists.capacity = count;
        Array<u16>* block = reinterpret_cast<Array<u16>*>(static_cast<uintptr_t>(newBlock(count * kListBytes)));
        lists.items.address = addressOf(block);
        Array<u16>* element = block;
        for (u32 i = 0; i < count; ++i, ++element) {
            if (element) *element = {};
        }
    }
    call(exe::fn::other::memset, 0, {map, 0, kMapBytes});
    lists.count = count;
    frameWord<u32>(entry, kEdgeMap + kMapBytes) = 0;                       // the edge map's count
    scratch.items.address = 0;
    scratch.count = 0;

    // the table of one word per triangle, zero; nothing reads it again
    const u32 triangleTotal = static_cast<u32>(triangleCount);
    scratch.capacity = triangleTotal;
    scratch.block.address = scratch.items.address = newBlock(triangleTotal * sizeof(u16));
    for (u32 i = 0; i < triangleTotal; ++i) {
        u16* word = scratch.items.get() + i;
        if (word) *word = 0;
    }
    scratch.count = triangleTotal;

    // every triangle: the neighbours of its corners, and its faces on the three edges
    const Triangle* triangle = triangles;
    for (s32 face = 0; face < triangleCount; ++face, ++triangle) {
        const u32 a = triangle->corner[0], b = triangle->corner[1], c = triangle->corner[2];
        const u32 listsAddress = entry + kNeighbourLists;
        addNeighbour(listsAddress, a, b);
        addNeighbour(listsAddress, b, a);
        addNeighbour(listsAddress, a, c);
        addNeighbour(listsAddress, c, a);
        addNeighbour(listsAddress, b, c);
        addNeighbour(listsAddress, c, b);
        setEdge(edges[0], a, b);
        setEdge(edges[1], a, c);
        setEdge(edges[2], b, c);
        for (u32 k = 0; k < kEdgesPerTriangle; ++k) {
            Edge& edge = edges[k];
            callWith<s32>(exe::fn::other::DYN_EdgeHashMap_Find_00407A50, {{&Cpu::ecx, &edge}, {&Cpu::eax, entry + kFoundEdge}}, {map});
            if (Edge* old = found.get()) {
                addFace(*old, static_cast<u16>(face));
            } else {
                addFace(edge, static_cast<u16>(face));
                callWith<s32>(exe::fn::other::DYN_EdgeHashMap_FindOrInsert_00407AF0, {{&Cpu::ebx, &edge}, {&Cpu::edi, map}}, {});
            }
        }
    }

    // the neighbours of all vertices one behind the other: how many, then which
    Array<u16>& table = hull->neighbours;
    const u32 total = count + kNeighboursPerTriangle * triangleTotal;
    if (total > table.count) {
        if (total > table.capacity) growArray(table, total);
        for (u32 i = table.count; i < total; ++i) {
            u16* word = table.items.get() + i;
            if (word) *word = 0;
        }
    }
    table.count = total;
    u32 next = 0;
    for (u32 i = 0; static_cast<s32>(count) > 0 && i < count; ++i) {
        const Array<u16>& list = lists.items.get()[i];
        hull->vertices.items.get()[i].firstNeighbour = static_cast<u16>(next);
        table.items.get()[next++] = static_cast<u16>(list.count);
        for (s32 j = 0; j < static_cast<s32>(list.count); ++j) table.items.get()[next++] = list.items.get()[j];
    }

    // the farthest vertex in each of the 26 directions
    float* direction = x32::gp<float>(entry + kScratch);
    for (s32 x = -kAround; x <= kAround; ++x) {
        for (s32 y = -kAround; y <= kAround; ++y) {
            for (s32 z = -kAround; z <= kAround; ++z) {
                if (x == 0 && y == 0 && z == 0) continue;
                direction[0] = static_cast<float>(x);
                direction[1] = static_cast<float>(y);
                direction[2] = static_cast<float>(z);
                const u32 vertex = callWith<s32>(exe::fn::render::DYN_ConvexHull_SupportVertex_00C35BF0, {{&Cpu::edi, entry + kScratch}}, {hull});
                hull->farthest[x + kAround][y + kAround][z + kAround] = static_cast<u16>(vertex);
            }
        }
    }

    // what was made for the work goes back
    u32 answer = 0;
    if (scratch.block) freeBlock(scratch.block.address);
    answer = call(exe::fn::other::DYN_EdgeHashMap_Clear_00408340, 0, {map});
    if (lists.items) {
        for (u32 i = 0; i < count; ++i) {
            const Array<u16>& list = lists.items.get()[i];
            if (list.items) answer = freeBlock(list.items.address);
        }
        answer = freeBlock(lists.items.address);
    }
    return answer;
}

x32::Rep rows[] = {
    {0xC389C0, "ships_convex_hull_build_vertex_adjacency", "buildVertexAdjacency", GAME_MEMBER(buildVertexAdjacency)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00C389C0 = GAME_MEMBER(buildVertexAdjacency); extern "C" void k3_00C389C0(x32::Cpu& c) { k3a_00C389C0(c); }   // K3 direct target
}  // namespace
}  // namespace ships_convex_hull_build_vertex_adjacency
