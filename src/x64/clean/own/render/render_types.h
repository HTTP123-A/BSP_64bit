// render_types.h - what is drawn: nodes of a scene, models, their geometry in sections, materials, textures, cameras, the renderer.
#pragma once
#include "../shared/limits.h"
#include "../shared/containers.h"
#include "../shared/vectors.h"

namespace game::render {
struct Vec2 { float x, y; };
struct Vec4 { float x, y, z, w; };
struct Size { u32 width, height; };
struct Sphere { Vec3 centre; float radius; };
static_assert(sizeof(Vec4) == 16);

// objects made by a function of the game come with one user, the maker: adopt takes his place
template <class T> void adopt(Counted<T>& place, T* made) {
    place.set(nullptr);
    place.address = addressOf(made);
}
template <class T> void letGo(T* object) { if (object) { Counted<T> last{{addressOf(object)}}; last.set(nullptr); } }
template <class T, class... MORE> void clearAll(Counted<T>& first, MORE&... more) {
    first.set(nullptr);
    if constexpr (sizeof...(more) > 0) clearAll(more...);
}

// ---- textures and buffers; used only through their tables
struct LockedPixels { s32 pitch; Ref<u8> pixels; };
struct Surface : CountedObject {
    u32 width() { return callVirtual(this, 7); }
    u32 height() { return callVirtual(this, 8); }
    LockedPixels lock(u32 flags) { LockedPixels p{}; callVirtual(this, 11, {&p, 0, flags}); return p; }
    void unlock() { callVirtual(this, 12); }
    void copyFrom(Surface* other) { callVirtual(this, 14, {other, 0, 0}); }
};
struct Texture : CountedObject {
    String name;                                                          // the file it came from (0xB33E40 gives its address)
    u8 unknown10[4]; u32 levels;
    Surface* surface(u32 level) { return callVirtual<Surface*>(this, 12, {level, 0}); }                                // a new user
    LockedPixels lock(u32 level) { LockedPixels p{}; callVirtual(this, 13, {level, &p, 0, 0}); return p; }
    void unlock(u32 level) { callVirtual(this, 14, {level}); }
    u32 width() { return callVirtual(this, 15); }
    u32 height() { return callVirtual(this, 16); }
};
AT(Texture, name, 0x8); AT(Texture, levels, 0x14);
struct VertexStream : CountedObject {
    Ref<u8> bytes; u32 stride;                                            // bytes: only while it is locked
    u8 a[0x24]; s32 colourAt, redAt, greenAt, blueAt, alphaAt;            // places in a point, below 0: it has no such number
    void* lock(u32 first, u32 count, u32 flags) { return callVirtual<void*>(this, 4, {first, count, flags}); }
    void unlock() { callVirtual(this, 5); }
    u32 count() { return callVirtual(this, 8); }
};
struct IndexStream : CountedObject {
    u16* lock() { return callVirtual<u16*>(this, 3, {0, 0, 0}); }
    void unlock() { callVirtual(this, 4); }
};
AT(VertexStream, colourAt, 0x34);
struct VertexLayout : CountedObject { u8 a[0xC4]; u32 stride; };
AT(VertexLayout, stride, 0xCC);

// ---- materials and geometry
struct TextureSlot { u8 a[0x10]; Ref<Texture> texture; };
struct MaterialParameter { String name; };                                // a value of the material's own for its shaders (all of it: effects/material_effect_draw.cpp)
struct Material : CountedObject {
    static constexpr int kMostTextures = 9, kMostParameters = 32;
    u32 unknown8; Ref<CountedObject> unknownC;                            // ? unknownC: shared by the copies of the material
    Ref<Texture> textures[kMostTextures]; s16 textureCount;
    u8 a[2], colours[0x44]; Ref<CountedObject> effect;
    Ref<MaterialParameter> parameters[kMostParameters]; s32 parameterCount;
    s32 unknown104, unknown108; u8 isCopy, isUserOfC, b[2];
};
AT(Material, textures, 0x10); AT(Material, textureCount, 0x34); AT(Material, colours, 0x38); AT(Material, effect, 0x7C);
AT(Material, parameters, 0x80); AT(Material, parameterCount, 0x100); AT(Material, isUserOfC, 0x10D);
static_assert(sizeof(Material) == 0x110);
enum Primitive : u32 { kTriangleList = 4, kTriangleStrip = 5 };
struct Section : CountedObject {                                          // one draw call
    u32 primitive, baseVertex, vertexCount, firstIndex, primitiveCount, unknown1C;
    Counted<Material> material;
    float bounds[6]; Counted<VertexStream> streams[4];
    s32 streamCount; Counted<VertexLayout> layout;                        // the exe counts with a sign (B86559 jle)
};
AT(Section, material, 0x20); AT(Section, streams, 0x3C); AT(Section, layout, 0x50);
struct Geometry : CountedObject {
    u8 a[0x4C]; Ref<Counted<Section>> sections; u32 sectionCount, sectionRoom;
    Ref<IndexStream> indexes; Counted<VertexStream> streams[limits::kInlineVertexStreams];          // read them through mesh_streams (shared/mesh_streams.h)
    s32 streamCount;
    u8 b[0xBC - 0x80];
};
AT(Geometry, sections, 0x54); AT(Geometry, sectionCount, 0x58); AT(Geometry, indexes, 0x60); AT(Geometry, streams, 0x64); AT(Geometry, streamCount, 0x7C);
static_assert(sizeof(Geometry) == 0xBC);

// ---- the scene
enum NodeFlag : u8 { kWorldIsFresh = 2 };
struct Scene;
struct Node {
    u32 table;
    u8 a[0x2C]; Ref<Node> parent, firstChild; u32 childCount; Ref<Node> next, previous;
    u8 b[0x5C - 0x44]; u8 flags;
    u8 c[0xF0 - 0x5D]; Matrix world;                                      // by worldOf, so that it is fresh
    u8 d[0x138 - 0x130]; u32 drawFlags; u8 d2[0x178 - 0x13C]; float detail;                                    // of a camera
    u8 e[0x180 - 0x17C]; Ref<Geometry> geometry;                          // of a model
};
AT(Node, parent, 0x30); AT(Node, next, 0x3C); AT(Node, flags, 0x5C); AT(Node, world, 0xF0); AT(Node, detail, 0x178); AT(Node, geometry, 0x180);
using Model = Node;
using Camera = Node;
struct FrameTargets : CountedObject {};
struct Viewport : CountedObject {};
struct Handle : CountedObject { Ref<void> object; };                      // others may watch an object: they hold the handle, which loses its object when that dies
struct Watched : CountedObject { Ref<Handle> handle; };
static_assert(sizeof(Watched) == 12);
struct Scene : Watched {};
}  // namespace game::render
