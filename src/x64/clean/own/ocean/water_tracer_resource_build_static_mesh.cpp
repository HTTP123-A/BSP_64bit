// by hand: fix_scene, 15.12.2026; the judge: proven
#include "water_tracer_resource_build_static_mesh_calls.h"

namespace game::ocean_water_tracer_resource_build_static_mesh {
namespace {
// BACBD0
enum DeviceFunction { kGetDeclaration = 14, kMakeVertexBuffer = 23, kMakeIndexBuffer = 24 };
enum VertexBufferFunction { kLockVertices = 4, kUnlockVertices = 5 };
enum IndexBufferFunction { kLockIndices = 3, kUnlockIndices = 4 };
enum CurveFunction { kValueAt = 2 };
constexpr s32 kFormatIndex16 = 101;

struct Curves {
    Curve* shape;                                                         // half width by distance
    Curve* across;                                                        // height from the middle to the side
    Curve* along;                                                         // height by distance
};
struct Sizes {
    float halfWidth, height, length;
    float textureLength, fading;
};

float curved(float place, float exponent) {
    if (!(exponent > 1.0f)) return place;
    const float logarithm = float(std::log(double(place)));
    const float power = logarithm * exponent;
    return float(std::exp(double(power)));
}

float fadedAt(float distance, float fading) {
    const float square = distance * fading;
    const float root = std::sqrt(square);
    return root < 0.0f ? 0.0f : root > 1.0f ? 1.0f : root;
}

void fillRow(TracerVertex* vertex, s32 count, float distance, bool isFlat, const Curves& curves, const Sizes& sizes) {
    for (u32 i = 0; i < u32(count); ++i, ++vertex) {
        const float x = float(2.0 * (double(i) / double(count - 1) - 0.5));
        float height = 0.0f;
        if (!isFlat) {
            const double atRow = callVirtualFloat(curves.along, kValueAt, {distance});
            height = float(callVirtualFloat(curves.across, kValueAt, {x > 0.0f ? x : -x}) * atRow);
        }
        vertex->place.x = callVirtualFloat(curves.shape, kValueAt, {distance}) * (x * sizes.halfWidth);
        vertex->place.y = height * sizes.height;
        vertex->place.z = -distance * sizes.length;
        vertex->one = 1.0f;
        const double u = x * 0.5 + 0.5;
        vertex->u = float(isFlat ? u + u : u);
        vertex->v = sizes.length * (distance * sizes.textureLength);
        vertex->strength = 1.0f - fadedAt(distance, sizes.fading);
        vertex->distance = distance;
    }
}

// a band of triangles between two rows each
void fillIndices(u16* index, const s32* counts, u32 rows) {
    u32 upper = 0, lower = counts[0];
    for (u32 row = 0; row < rows - 1; ++row) {
        u32 a = upper, b = lower, c = upper + 1;
        for (u32 left = counts[row] + counts[row + 1] - 2; left > 0; --left) {
            *index++ = u16(a);
            *index++ = u16(b);
            *index++ = u16(c);
            a = b;
            b = c;
            c = a + 1;
        }
        upper += counts[row];
        lower += counts[row + 1];
    }
}

void WaterTracerResource_BuildStaticMesh(WaterTracerResource* self, u32 rows, float exponent, u8 isFlat, const Ref<s32>* counts, const Ref<Curve>* shape,
                                         const Ref<Curve>* across, const Ref<Curve>* along, u32, u32, float halfWidth, float height, float length, float textureLength, float fading) {
    self->height = height;
    Declaration* declaration{};
    {
        const OwnedString name(pointer<char>(game::exe::var::text::watertracerskinedstatic_mvfm));
        declaration = callVirtual<Declaration*>(g_device.get(), kGetDeclaration, {&name});
    }
    auto* vertexBuffer = callVirtual<VertexBuffer*>(g_device.get(), kMakeVertexBuffer, {self->vertexTotal, 1, declaration});
    letGo(declaration);
    auto* vertex = callVirtual<TracerVertex*>(vertexBuffer, kLockVertices, {0, 0, 0});

    const float width = halfWidth + halfWidth;
    const float lengthSquare = length * length, widthSquare = width * width;
    const float square = lengthSquare + widthSquare;
    const float diagonal = std::sqrt(square);
    self->middle = {0.0f, height * 0.5f, -length * 0.5f};
    self->radius = diagonal * 0.5f;

    const Curves curves{shape->get(), across->get(), along->get()};
    const Sizes sizes{halfWidth, height, length, textureLength, fading};
    const s32* rowCounts = counts->get();
    const float step = float(1.0 / double(s32(rows - 1)));
    float place = 0.0f;
    self->triangleTotal = 0;
    for (u32 row = 0; row < rows; ++row, place += step) {
        fillRow(vertex, rowCounts[row], curved(place, exponent), isFlat != 0, curves, sizes);
        vertex += rowCounts[row];
        if (row < rows - 1) self->triangleTotal += rowCounts[row] + rowCounts[row + 1] - 2;
    }

    auto* indexBuffer = callVirtual<IndexBuffer*>(g_device.get(), kMakeIndexBuffer, {self->triangleTotal * 3 + 100, 1, kFormatIndex16});
    fillIndices(callVirtual<u16*>(indexBuffer, kLockIndices, {0, 0, 0}), rowCounts, rows);
    callVirtual(vertexBuffer, kUnlockVertices);
    callVirtual(indexBuffer, kUnlockIndices);

    auto* room = exe::MeshObject_AllocationContextEntry();
    self->geometry.address = addressOf(room ? exe::MeshObject_Construct(room) : nullptr);
    exe::Geometry_SetVertexStream(self->geometry, 0, vertexBuffer);
    letGo(vertexBuffer);
    exe::Geometry_SetIndexStream(self->geometry, indexBuffer);
    letGo(indexBuffer);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::WaterTracerResource_BuildStaticMesh), "ocean_water_tracer_resource_build_static_mesh", "WaterTracerResource_BuildStaticMesh", GAME_MEMBER(WaterTracerResource_BuildStaticMesh)},
};
const bool installed = install(rows);
}  // namespace
}
