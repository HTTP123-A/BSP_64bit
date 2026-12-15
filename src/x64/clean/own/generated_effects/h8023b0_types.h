#pragma once
#include "../auto/auto_support.h"

namespace game::h8023b0 {
#pragma pack(push, 1)
struct Device;
struct Declaration;
struct VertexBuffer;
struct IndexBuffer;
struct VertexLayout;
struct Geometry;
struct Material;
struct Texture;
struct Effect;
struct Scene;
struct RainParameters {
    String texture;
    float dropCount;
    float length;
    float lengthSpread;
    float speed;
    float speedSpread;
    Vec3 wind;
    float field_28;
    float boxRadius;
    s32 color;
};
struct Drop {
    Vec3 place;
    float length;
    float speed;
};
struct Drops {
    s32 allocator;
    Ref<Drop> first, last, limit;
};
struct RainModel {
    u8 unknown_0[0x184];
    Drops drops;
    Vec3 cameraPlace;
    Vec3 cameraWay;
    Ref<Effect> thunder;
    s32 field_1B0;
    Ref<Effect> cloud;
    s32 field_1B8;
    Ref<Effect> splashes;
    s32 field_1C0;
    RainParameters parameters;
    float unitSpeed[3];
    float boxCenter[3];
    float time;
};
static_assert(offsetof(RainModel, time) == 0x210);
struct RainVertex {
    Vec3 place;
    s32 color;
    float u;
    float v;
    float width;
    float height;
    Vec3 wind;
};
static_assert(sizeof(RainVertex) == 44);
struct DrawSection {
    u8 unknown_0[0x8];
    s32 primitiveType;
    s32 firstVertex;
    s32 vertexCount;
    s32 firstIndex;
    s32 primitiveCount;
};
struct VertexStreams {
    Ref<Declaration> declarations[4];
    s32 count;
};
struct PlayerCamera {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    Vec3 place;
};
struct Game {
    u8 unknown_0[0x19EC];
    Ref<Scene> scene;
    u8 unknown_19F0[0xC];
    Ref<PlayerCamera> playerCamera;
};
#pragma pack(pop)
}
