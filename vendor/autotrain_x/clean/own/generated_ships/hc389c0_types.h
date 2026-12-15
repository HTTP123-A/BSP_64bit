#pragma once
#include "../auto/auto_support.h"

namespace game::hc389c0 {
#pragma pack(push, 1)
struct HullVertex { Vec3 place; u16 neighbours; u16 unknown_E; };          // neighbours: where its list starts
template <class T> struct Array { Ref<T> items; u32 count, capacity; };
struct ConvexHull {
    Array<HullVertex> vertices;
    Array<u16> neighbours;                                                // for every vertex: how many, then their numbers
    Vec3 lowest, highest;
    u16 support[3][3][3];                                                 // the farthest vertex in the directions -1, 0, 1 of x, y, z
};
static_assert(sizeof(ConvexHull) == 0x66);
struct Edge { u16 low, high; u16 faces[2]; s32 faceCount; };
static_assert(sizeof(Edge) == 0xC);
struct EdgeMap { u32 buckets[128]; u32 count; };
struct FoundAndEdges { Ref<Edge> found; Edge edges[3]; };
#pragma pack(pop)
}
