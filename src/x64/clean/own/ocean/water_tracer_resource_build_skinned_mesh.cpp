// by hand: fix_scene, 15.12.2026; the judge: proven
#include "water_tracer_resource_build_skinned_mesh_calls.h"

namespace game::ocean_water_tracer_resource_build_skinned_mesh {
namespace {
// BAD150
enum DeviceFunction { kGetDeclaration = 14, kMakeVertexBuffer = 23, kMakeIndexBuffer = 24 };
enum VertexBufferFunction { kLockVertices = 4, kUnlockVertices = 5 };
enum IndexBufferFunction { kLockIndices = 3, kUnlockIndices = 4 };
enum CurveFunction { kValueAt = 2 };
constexpr s32 kFormatIndex16 = 101;

// counts: vertices of each row; the middle vertex exists twice in the buffer, one for each side
void fillVertices(WaterTracerResource* self, TracerVertex* vertex, u32 rows, float exponent, bool isFlat, const s32* counts, Curve* across, Curve* along) {
    float place = 0.0f;
    const float step = float(1.0 / double(s32(rows - 1)));
    for (u32 row = 0; row < rows; ++row, place += step) {
        float distance = place;
        if (exponent > 1.0f) {
            const float logarithm = float(std::log(double(place)));
            const float power = logarithm * exponent;
            distance = float(std::exp(double(power)));
        }
        const float last = float(self->levelCount - 1);
        const float level = -distance * (last > 1.0f ? last : 1.0f);
        for (u32 i = 0; i < u32(counts[row]); ++i) {
            const float x = float(2.0 * (double(i) / double(counts[row] - 1) - 0.5));
            float width = 0.0f;
            if (!isFlat) {
                const double atRow = callVirtualFloat(along, kValueAt, {distance});
                width = float(callVirtualFloat(across, kValueAt, {x > 0.0f ? x : -x}) * atRow);
            }
            if (x == 0.0f) exe::SkinedWaterTracer_BuildWidthProfile(self, vertex++, x, level, width, -1.0f);
            exe::SkinedWaterTracer_BuildWidthProfile(self, vertex++, x, level, width, x < 0.0f ? -1.0f : 1.0f);
        }
    }
}

u32 countTriangles(const s32* counts, u32 rows) {
    u32 triangles = 0;
    for (u32 row = 0; row + 1 < rows; ++row) triangles += counts[row] + counts[row + 1] - 2;
    return triangles;
}

// a band of triangles between two rows each, with a step over the double vertex in the middle
void fillIndices(u16* index, const s32* counts, u32 rows) {
    u32 upper = 0, lower = counts[0] + 1;
    for (u32 row = 0; row < rows - 1; ++row) {
        const s32 triangles = counts[row] + counts[row + 1] - 2;
        u32 a = upper, b = lower, c = upper + 1;
        for (u32 i = 0; i < u32(triangles); ++i) {
            *index++ = u16(a);
            *index++ = u16(b);
            *index++ = u16(c);
            a = b;
            b = c;
            c = a + 1;
            if (i == u32(triangles / 2 - 1)) {
                a = c;
                ++b;
                ++c;
            }
        }
        upper += counts[row] + 1;
        lower += counts[row + 1] + 1;
    }
}

// the triangles at the start of the buffer that a level needs
void countForLevel(WaterTracerResource* self, s32 level, const TracerVertex* vertices, const u16* index, u32 triangles) {
    s32 highest = 0, count = 0;
    const auto isInside = [&](u16 vertex) {
        highest = std::max(highest, s32(vertex));
        for (const float needed : vertices[vertex].levels) if (needed > float(level)) return false;
        return true;
    };
    while (u32(count) < triangles && isInside(index[0]) && isInside(index[1]) && isInside(index[2])) {
        ++count;
        index += 3;
    }
    self->vertexCounts.get()[level] = count > 0 ? highest + 1 : 0;
    self->triangleCounts.get()[level] = count;
}

void WaterTracerResource_BuildSkinnedMesh(WaterTracerResource* self, u32 rows, float exponent, u8 isFlat, const Ref<s32>* counts, const Ref<Curve>* across, const Ref<Curve>* along) {
    self->vertexTotal += s32(rows);
    Declaration* declaration{};
    {
        const OwnedString name(pointer<char>(game::exe::var::text::watertracerskined_mvfm));
        declaration = callVirtual<Declaration*>(g_device.get(), kGetDeclaration, {&name});
    }
    auto* vertexBuffer = callVirtual<VertexBuffer*>(g_device.get(), kMakeVertexBuffer, {self->vertexTotal, 1, declaration});
    letGo(declaration);
    auto* vertices = callVirtual<TracerVertex*>(vertexBuffer, kLockVertices, {0, 0, 0});
    fillVertices(self, vertices, rows, exponent, isFlat != 0, counts->get(), across->get(), along->get());

    const u32 triangles = countTriangles(counts->get(), rows);
    auto* indexBuffer = callVirtual<IndexBuffer*>(g_device.get(), kMakeIndexBuffer, {triangles * 3, 1, kFormatIndex16});
    auto* indices = callVirtual<u16*>(indexBuffer, kLockIndices, {0, 0, 0});
    fillIndices(indices, counts->get(), rows);
    for (u32 level = 0; level < self->levelCount; ++level) countForLevel(self, level, vertices, indices, triangles);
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
    {EXE_ROW(fn::ocean::WaterTracerResource_BuildSkinnedMesh), "ocean_water_tracer_resource_build_skinned_mesh", "WaterTracerResource_BuildSkinnedMesh", GAME_MEMBER(WaterTracerResource_BuildSkinnedMesh)},
};
const bool installed = install(rows);
}  // namespace
}
