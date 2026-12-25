// flag_cloth_lock.cpp - the cloth of a waving flag goes to the renderer: every point of the cloth (hot_flag.cpp moves them) becomes two vertices, one for each
// side. The vertices of the front side come first, then those of the back side with the opposite normals.
// own/fx/flags.cpp ([flags] in replace.ini) wraps this address: with its GPU flags the function here does not run.
#include "own/shared/memory.h"
#include "own/shared/owners.h"
#include "own/exe/addresses.h"

namespace effects_flag_cloth_lock {
namespace {
using namespace ::game;

struct ParticleWorld { u8 unknown00[0x30]; Ref<Lock> lock; };
struct TextureCorner { float u, v; };
struct VertexStream {
    u32 table;
    s32 users;
    Ref<u8> bytes;                                                        // only while it is locked
    s32 stride;
    s32 placeAt;                                                          // places in a vertex, below 0: it has no such part
    u8 unknown14[8];
    s32 normalAt;
    u8 unknown20[8];
    s32 textureAt;
    u8 unknown2C[8];
    s32 colourAt;                                                         // four bytes; without them the colour is four floats
    s32 redAt, greenAt, blueAt, alphaAt;
};
struct FlagCloth {
    u32 unknown00;
    s32 pointCount;
    Ref<Vec3> places;
    u8 unknown0C[0x10];
    Ref<Vec3> normals;
    u8 unknown20[0x1C];
    s32 columns, rows;
    u8 unknown44[0x20];
    TextureCorner topLeft, bottomRight;                                   // ? which end of the rows is up
    u8 unknown74[4];
    Ref<VertexStream> vertices;
};
AT(ParticleWorld, lock, 0x30);
AT(VertexStream, bytes, 0x8); AT(VertexStream, placeAt, 0x10); AT(VertexStream, normalAt, 0x1C); AT(VertexStream, textureAt, 0x28); AT(VertexStream, colourAt, 0x34);
AT(VertexStream, alphaAt, 0x44);
AT(FlagCloth, places, 0x8); AT(FlagCloth, normals, 0x1C); AT(FlagCloth, columns, 0x3C); AT(FlagCloth, topLeft, 0x64); AT(FlagCloth, vertices, 0x78);

constexpr int kLockVertices = 4, kUnlockVertices = 5;                     // class table of a vertex stream
constexpr u32 kWhite = ~0u;
constexpr s32 kSides = 2;
constexpr float kNormalScale = 0.5f;

Lock* rendererLock() { return owners::particleWorld<Ref<ParticleWorld>>()->lock.get(); }

template <class T> T& part(u8* vertex, s32 at) { return *reinterpret_cast<T*>(vertex + at); }
void writeVertex(const VertexStream& stream, s32 index, const Vec3& place, const Vec3& normal, const TextureCorner& texture) {
    u8* vertex = stream.bytes.get() + stream.stride * index;
    part<Vec3>(vertex, stream.placeAt) = place;
    part<Vec3>(vertex, stream.normalAt) = normal;
    part<TextureCorner>(vertex, stream.textureAt) = texture;
    if (stream.colourAt >= 0) part<u32>(vertex, stream.colourAt) = kWhite;
    else for (const s32 at : {stream.redAt, stream.greenAt, stream.blueAt, stream.alphaAt}) part<float>(vertex, at) = 1.0f;
}
bool isWritable(const VertexStream& stream, s32 vertexCount) {
    return stream.bytes && call(::game::exe::var::rdata::rdata_CE1C00, 0, {stream.bytes.address + stream.placeAt, stream.stride * vertexCount}) != 0;
}
float between(float first, float last, float share) { return first + (last - first) * share; }

void writePoints(const FlagCloth& cloth, const VertexStream& stream) {
    const s32 columns = cloth.columns, rows = cloth.rows, points = cloth.pointCount;
    for (s32 i = 0; i < points; ++i) {
        const Vec3 place = cloth.places.get()[i], normal = cloth.normals.get()[i];
        const float column = static_cast<float>(i % columns) / static_cast<float>(columns - 1);
        const float row = static_cast<float>(i / columns) / static_cast<float>(rows - 1);
        const TextureCorner texture{between(cloth.topLeft.u, cloth.bottomRight.u, column), between(cloth.topLeft.v, cloth.bottomRight.v, row)};
        writeVertex(stream, i, place, {-normal.x * kNormalScale, -normal.y * kNormalScale, -normal.z * kNormalScale}, texture);
        writeVertex(stream, points + i, place, {normal.x * kNormalScale, normal.y * kNormalScale, normal.z * kNormalScale}, texture);
    }
}

// 70A710
void sendFlagCloth(FlagCloth* cloth) {
    const s32 vertexCount = cloth->pointCount * kSides;
    {
        const Guard guard(rendererLock());
        callVirtual(cloth->vertices.get(), kLockVertices, {vertexCount, 0, 0});
    }
    const VertexStream& stream = *cloth->vertices.get();
    if (isWritable(stream, vertexCount)) writePoints(*cloth, stream);
    const Guard guard(rendererLock());
    callVirtual(cloth->vertices.get(), kUnlockVertices);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::FlagCloth_LockVertexBuffer), "effects_flag_cloth_lock", "sendFlagCloth", GAME_MEMBER(sendFlagCloth)},
};
const bool installed = install(rows);
}  // namespace
}  // namespace effects_flag_cloth_lock
