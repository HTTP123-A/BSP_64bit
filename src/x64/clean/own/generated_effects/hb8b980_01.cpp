// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb8b980_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb8b980 {
namespace {
// B8B980
constexpr s32 kOpenVertices = 4, kCloseVertices = 5;                       // virtual functions
constexpr s32 kOpenIndices = 3, kCloseIndices = 4;
constexpr u32 kWhite = 0xFFFFFF;

// a disc: one vertex in the middle, count around it
void FlareGeometry_WriteDiscFan(Geometry* geometry, const Size* radius, u32 count) {
    const float step = float(6.2831854820251465 / count);
    Buffer* stream = exe::Geometry_GetVertexStream(geometry, 0);
    auto* vertex = callVirtual<FlareVertex*>(stream, kOpenVertices, {0, 0, 0});
    vertex->position = {0.0f, 0.0f, 0.0f};
    vertex->w = 1.0f;
    vertex->color = kWhite;
    float angle = 0.0f;
    for (u32 i = 0; i < count; ++i) {
        ++vertex;
        const float sine = float(std::sin(double(angle))), cosine = float(std::cos(double(angle)));
        vertex->position = {radius->x * cosine, radius->y * sine, 0.999f};
        vertex->w = 1.0f;
        vertex->color = kWhite;
        vertex->u = 0.5f;
        vertex->v = 0.5f;
        angle += step;
    }
    callVirtual(stream, kCloseVertices);
    Buffer* indices = geometry->indices.get();
    auto* index = callVirtual<u16*>(indices, kOpenIndices, {0, 0, 0});
    for (u32 i = 0; i < count; ++i) {
        *index++ = 0;
        *index++ = u16(i + 1);
        *index++ = u16((i + 1) % count + 1);
    }
    callVirtual(indices, kCloseIndices);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FlareGeometry_WriteDiscFan), "auto_effects", "FlareGeometry_WriteDiscFan", GAME_STDCALL(FlareGeometry_WriteDiscFan)},
};
extern "C" const x32::Fn k3a_00B8B980 = GAME_STDCALL(FlareGeometry_WriteDiscFan); extern "C" void k3_00B8B980(x32::Cpu& c) { k3a_00B8B980(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
