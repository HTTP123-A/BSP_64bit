#pragma once
#include "../auto/auto_support.h"

namespace game::ships_dyn_convex_hull_generate_triangles {
#pragma pack(push, 1)
struct HullDescription {
    u32 flags;                                                            // 1: triangles, 2: the other way round
    u32 pointCount;
    s32 points;
    s32 stride;
    float normalEpsilon;
    u8 unknown_14[0x4];
    s32 maxVertices;
};
struct HullResult {
    u8 arePolygons;                                                       // every face starts with its number of points
    u8 unknown_1[0x3];
    u32 pointCount;
    Ref<Vec3> points;
    u32 faceCount, indexCount;
    Ref<u32> indices;
};
static_assert(sizeof(HullResult) == 0x18);
#pragma pack(pop)
}
