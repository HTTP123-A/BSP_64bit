#pragma once
#include "../auto/auto_support.h"

namespace game::ocean_water_tracer_resource_build_static_mesh {
#pragma pack(push, 1)
struct Device;
struct Declaration;
struct VertexBuffer;
struct IndexBuffer;
struct Geometry;
struct Curve;
struct TracerVertex {
    Vec3 place;
    float one;
    float u;
    float v;
    float strength;                                                       // 1 at the ship, 0 far away
    float distance;
};
static_assert(sizeof(TracerVertex) == 32);
struct WaterTracerResource {
    u8 unknown_0[0x8];
    float height;
    Ref<Geometry> geometry;
    u8 unknown_10[0x20];
    s32 vertexTotal;
    s32 triangleTotal;
    Vec3 middle;                                                          // a ball around all of it
    float radius;
};
#pragma pack(pop)
}
