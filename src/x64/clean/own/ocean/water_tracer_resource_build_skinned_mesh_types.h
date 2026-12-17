#pragma once
#include "../auto/auto_support.h"

namespace game::ocean_water_tracer_resource_build_skinned_mesh {
#pragma pack(push, 1)
struct Device;
struct Declaration;
struct VertexBuffer;
struct IndexBuffer;
struct Geometry;
struct Curve;
struct TracerVertex {
    u8 unknown_0[0x10];
    float levels[3];
    u8 unknown_1C[0x24];
};
static_assert(sizeof(TracerVertex) == 64);
struct WaterTracerResource {
    u8 unknown_0[0xC];
    Ref<Geometry> geometry;
    u32 levelCount;
    u8 unknown_14[0x4];
    Ref<s32> vertexCounts;                                                // to draw, for each level
    u8 unknown_1C[0x8];
    Ref<s32> triangleCounts;
    u8 unknown_28[0x8];
    s32 vertexTotal;
};
#pragma pack(pop)
}
