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
    float light;                                                          // the game: how far the box is in front of the camera; ours: 1 + 50 x this = brightness of the corners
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
    u8 flags;                                                             // 2: the world matrix is fresh
    u8 unknown_5D[0x93];
    float world[8];
    Vec3 front;
    float unknown_11C;
    Vec3 place;
    u8 unknown_12C[0x6C];
    s32 isSpecial;                                                        // no rain for such a camera
    u8 unknown_19C[0x2C];
    float aspect;
};
static_assert(offsetof(PlayerCamera, place) == 0x120 && offsetof(PlayerCamera, isSpecial) == 0x198 && offsetof(PlayerCamera, aspect) == 0x1C8);
struct RainView {                                                         // what is drawn now
    u8 unknown_0[0x8];
    Ref<PlayerCamera> camera;
};
struct AmbientLight { u8 unknown_0[0x18]; float colour[4]; };                 // render/lights.cpp Ambient, Light
struct SunLight { u8 unknown_0[0x184]; float diffuse[4]; };
struct Game {
    u8 unknown_0[0x19EC];
    Ref<Scene> scene;
    u8 unknown_19F0[4];
    Ref<AmbientLight> ambient;
    Ref<SunLight> sun;
    Ref<PlayerCamera> playerCamera;
};
static_assert(offsetof(Game, playerCamera) == 0x19FC);
#pragma pack(pop)
}
