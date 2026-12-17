#pragma once
#include "../auto/auto_support.h"

namespace game::effects_fog_cloud_model_create {
#pragma pack(push, 1)
struct FogCloudModel {
    s32 vtable;
};
struct Geometry;
struct MeshObject;
struct Material;
struct Declaration;
struct VertexBuffer;
struct IndexBuffer;
struct Node;
struct Device;
struct CloudVertex {
    Vec3 place;
    Vec3 normal;                                                          // not set
    s32 color;
    float u;
    float v;
};
static_assert(sizeof(CloudVertex) == 36);
struct DrawSection {
    u8 unknown_0[0x8];
    s32 primitiveType;
    s32 firstVertex;
    s32 vertexCount;
    s32 firstIndex;
    s32 primitiveCount;
};
struct Game {
    u8 unknown_0[0x19EC];
    Ref<Node> root;
};
#pragma pack(pop)
}
